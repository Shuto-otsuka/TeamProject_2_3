#include <FoundationEngine/World/Command/ActorCommand.h>
#include <FoundationEngine/World/Actor/Actor.h>
#include <FoundationEngine/World/Actor/ActorAccessor.h>
#include <FoundationEngine/World/ECS/Component/Active.h>
#include <FoundationEngine/World/World.h>
#include <FoundationEngine/World/WorldAccessor.h>

namespace SeedCore
{
	/**
	* [JP]
	* 作ったばかりの Actor から、子孫と親と並びの位置を覚える。
	*
	* @brief 操作を作る
	* @param world 作った Actor があるワールド
	* @param cache Actor を作り直すときに使うリソース
	* @param actor 作ったばかりの Actor
	* @note  Actor を作って、並びの位置を決めてから呼ぶ
	*
	* [EN]
	* Remembers the descendants, parent and sibling position of a newly created actor.
	*
	* @brief Creates the operation
	* @param world The world the created actor is in
	* @param cache The resources used to rebuild the actor
	* @param actor The newly created actor
	* @note  Call this after creating the actor and placing it among its siblings
	*/
	ActorCreateCommand::ActorCreateCommand(World& world, ResourceCache& cache, Actor actor) : world_(world), cache_(cache)
	{
		BlueprintNode::Capture(actor, nodes_);

		ActorRegistry& actors = WorldAccessor::Actors(world_);
		EntityID entityID = ActorAccessor::GetEntity(actor).GetID();
		const ActorRecord* record = actors.Record(entityID);
		if (!record)
		{
			return;
		}

		/// [JP] 親と、すぐ前の兄弟を覚える。先頭にいるときは前の兄弟はいない
		/// [EN] Remember the parent and the sibling just before; there is none when it is first
		const ActorRecord* parent = actors.Record(record->parent_);
		parent_ = parent ? parent->persistentID_ : 0;

		EntityID head = parent ? parent->child_ : actors.Root();
		previous_ = head == entityID ? 0 : actors.Record(record->previousSibling_)->persistentID_;
	}

	/**
	* [JP]
	* 覚えておいた Actor を作り直し、元の位置へ置く。
	*
	* @brief やり直す
	*
	* [EN]
	* Rebuilds the remembered actor and puts it back in its place.
	*
	* @brief Redoes
	*/
	void ActorCreateCommand::Redo()
	{
		Actor parent = parent_ ? WorldAccessor::Find(world_, parent_) : Actor();

		DynamicArray<Actor> instantiated = BlueprintNode::Instantiate(world_, cache_, nodes_, parent, false);
		if (instantiated.empty() || !instantiated[0])
		{
			return;
		}

		instantiated[0].Move(previous_ ? WorldAccessor::Find(world_, previous_) : Actor());
	}

	/**
	* [JP]
	* 作った Actor を、子孫ごと消す。
	*
	* @brief 元に戻す
	*
	* [EN]
	* Destroys the created actor together with its descendants.
	*
	* @brief Undoes
	*/
	void ActorCreateCommand::Undo()
	{
		if (nodes_.empty())
		{
			return;
		}

		Actor actor = WorldAccessor::Find(world_, nodes_[0].persistentId_);
		if (actor)
		{
			world_.DestroyActor(actor, World::DestroyFlag::Companion);
		}
	}
}

namespace SeedCore
{
	/**
	* [JP]
	* 消す前の Actor から、中身と親と並びの位置を覚える。
	* 子を残すときは、子の位置・回転・大きさも覚える。
	*
	* @brief 操作を作る
	* @param world 消す Actor があるワールド
	* @param cache Actor を作り直すときに使うリソース
	* @param actor 消す Actor
	* @param flag  子も一緒に消すか、子を残すか
	* @note  Actor を消す前に呼ぶ
	*
	* [EN]
	* Remembers the contents, parent and sibling position of the actor before it is destroyed.
	* When children are kept, also remembers their position, rotation and scale.
	*
	* @brief Creates the operation
	* @param world The world the actor to destroy is in
	* @param cache The resources used to rebuild the actor
	* @param actor The actor to destroy
	* @param flag  Whether to destroy the children too or keep them
	* @note  Call this before destroying the actor
	*/
	ActorDeleteCommand::ActorDeleteCommand(World& world, ResourceCache& cache, Actor actor, World::DestroyFlag flag) : world_(world), cache_(cache), flag_(flag)
	{
		/// [JP] 子を残すときは、自分の中身だけを覚える
		/// [EN] When the children are kept, remember only this actor's own contents
		BlueprintNode::Capture(actor, nodes_);
		if (flag_ == World::DestroyFlag::Loneliness && !nodes_.empty())
		{
			nodes_.resize(1);
		}

		ActorRegistry& actors = WorldAccessor::Actors(world_);
		EntityID entityID = ActorAccessor::GetEntity(actor).GetID();
		const ActorRecord* record = actors.Record(entityID);
		if (!record)
		{
			return;
		}

		/// [JP] 親と、すぐ前の兄弟を覚える。先頭にいるときは前の兄弟はいない
		/// [EN] Remember the parent and the sibling just before; there is none when it is first
		const ActorRecord* parent = actors.Record(record->parent_);
		parent_ = parent ? parent->persistentID_ : 0;

		EntityID head = parent ? parent->child_ : actors.Root();
		previous_ = head == entityID ? 0 : actors.Record(record->previousSibling_)->persistentID_;

		if (flag_ != World::DestroyFlag::Loneliness)
		{
			return;
		}

		/// [JP] 残す子の、付け替わる前の位置・回転・大きさを覚える
		/// [EN] Remember the position, rotation and scale of each kept child before it moves
		for (Actor child : actor.Children())
		{
			Child entry;
			entry.id_ = actors.Record(ActorAccessor::GetEntity(child).GetID())->persistentID_;
			if (const Position* position = child.GetComponent<Position>())
			{
				entry.position_ = *position;
			}
			if (const Rotation* rotation = child.GetComponent<Rotation>())
			{
				entry.rotation_ = *rotation;
			}
			if (const Scale* scale = child.GetComponent<Scale>())
			{
				entry.scale_ = *scale;
			}
			children_.push_back(entry);
		}
	}

	/**
	* [JP]
	* Actor をもう一度消す。
	*
	* @brief やり直す
	*
	* [EN]
	* Destroys the actor again.
	*
	* @brief Redoes
	*/
	void ActorDeleteCommand::Redo()
	{
		if (nodes_.empty())
		{
			return;
		}

		Actor actor = WorldAccessor::Find(world_, nodes_[0].persistentId_);
		if (actor)
		{
			world_.DestroyActor(actor, flag_);
		}
	}

	/**
	* [JP]
	* 消した Actor を作り直して元の位置へ置く。子を残していたときは、子を付け直す。
	*
	* @brief 元に戻す
	*
	* [EN]
	* Rebuilds the destroyed actor in its place. If its children were kept, reattaches them.
	*
	* @brief Undoes
	*/
	void ActorDeleteCommand::Undo()
	{
		Actor parent = parent_ ? WorldAccessor::Find(world_, parent_) : Actor();

		DynamicArray<Actor> instantiated = BlueprintNode::Instantiate(world_, cache_, nodes_, parent, false);
		if (instantiated.empty() || !instantiated[0])
		{
			return;
		}

		Actor actor = instantiated[0];
		actor.Move(previous_ ? WorldAccessor::Find(world_, previous_) : Actor());

		/// [JP] 残した子を元の順に付け直し、覚えておいた位置・回転・大きさに戻す
		/// [EN] Reattach the kept children in their original order and restore their position, rotation and scale
		for (const Child& entry : children_)
		{
			Actor child = WorldAccessor::Find(world_, entry.id_);
			if (!child)
			{
				continue;
			}

			child.Parent(actor);
			if (Position* position = child.GetComponent<Position>())
			{
				*position = entry.position_;
			}
			if (Rotation* rotation = child.GetComponent<Rotation>())
			{
				*rotation = entry.rotation_;
			}
			if (Scale* scale = child.GetComponent<Scale>())
			{
				*scale = entry.scale_;
			}
		}
	}
}

namespace SeedCore
{
	/**
	* [JP]
	* 付け替える前の親と位置、付け替えた後の親と位置を覚える。
	*
	* @brief 操作を作る
	* @param world  Actor があるワールド
	* @param actor  親を付け替える Actor
	* @param parent 新しい親。ルートへ移すなら空の Actor
	* @note  付け替える前に呼ぶ。付け替えると、新しい親の子の一番後ろに入る
	*
	* [EN]
	* Remembers the parent and position before and after the change.
	*
	* @brief Creates the operation
	* @param world  The world the actor is in
	* @param actor  The actor whose parent changes
	* @param parent The new parent; an empty actor to move it to the root
	* @note  Call this before changing the parent; the actor goes after the new parent's last child
	*/
	ActorReparentCommand::ActorReparentCommand(World& world, Actor actor, Actor parent) : world_(world)
	{
		ActorRegistry& actors = WorldAccessor::Actors(world_);
		EntityID entityID = ActorAccessor::GetEntity(actor).GetID();
		const ActorRecord* record = actors.Record(entityID);
		if (!record)
		{
			return;
		}
		actor_ = record->persistentID_;

		/// [JP] 今の親と、すぐ前の兄弟を覚える
		/// [EN] Remember the current parent and the sibling just before
		const ActorRecord* oldParent = actors.Record(record->parent_);
		oldParent_ = oldParent ? oldParent->persistentID_ : 0;

		EntityID oldHead = oldParent ? oldParent->child_ : actors.Root();
		oldPrevious_ = oldHead == entityID ? 0 : actors.Record(record->previousSibling_)->persistentID_;

		/// [JP] 新しい親と、そこで前に来る兄弟(今の一番後ろの子)を覚える
		/// [EN] Remember the new parent and the sibling that will be just before (its current last child)
		const ActorRecord* newParent = parent ? actors.Record(ActorAccessor::GetEntity(parent).GetID()) : nullptr;
		newParent_ = newParent ? newParent->persistentID_ : 0;

		EntityID newHead = newParent ? newParent->child_ : actors.Root();
		newPrevious_ = newHead == EntityID{} ? 0 : actors.Record(actors.Record(newHead)->previousSibling_)->persistentID_;
	}

	/**
	* [JP]
	* 新しい親へ付け替え、その位置へ置く。
	*
	* @brief やり直す
	*
	* [EN]
	* Moves the actor to the new parent and position.
	*
	* @brief Redoes
	*/
	void ActorReparentCommand::Redo()
	{
		Actor actor = WorldAccessor::Find(world_, actor_);
		if (!actor)
		{
			return;
		}

		actor.Parent(newParent_ ? WorldAccessor::Find(world_, newParent_) : Actor());
		actor.Move(newPrevious_ ? WorldAccessor::Find(world_, newPrevious_) : Actor());
	}

	/**
	* [JP]
	* 前の親へ付け替え、前の位置へ戻す。
	*
	* @brief 元に戻す
	*
	* [EN]
	* Moves the actor back to the old parent and position.
	*
	* @brief Undoes
	*/
	void ActorReparentCommand::Undo()
	{
		Actor actor = WorldAccessor::Find(world_, actor_);
		if (!actor)
		{
			return;
		}

		actor.Parent(oldParent_ ? WorldAccessor::Find(world_, oldParent_) : Actor());
		actor.Move(oldPrevious_ ? WorldAccessor::Find(world_, oldPrevious_) : Actor());
	}
}

namespace SeedCore
{
	/**
	* [JP]
	* 今タグが付いているかと、変えた後に付けるかを覚える。
	*
	* @brief 操作を作る
	* @param world  Actor があるワールド
	* @param actor  タグを変える Actor
	* @param tag    変えるタグ
	* @param tagged 変えた後にタグを付けておくなら true
	* @note  タグを変える前に呼ぶ
	*
	* [EN]
	* Remembers whether the tag is on now and whether it is on after the change.
	*
	* @brief Creates the operation
	* @param world  The world the actor is in
	* @param actor  The actor whose tag changes
	* @param tag    The tag to change
	* @param tagged True to have the tag on after the change
	* @note  Call this before changing the tag
	*/
	ActorTagCommand::ActorTagCommand(World& world, Actor actor, const String& tag, Bool tagged) : world_(world), tag_(tag), oldTagged_(actor.HasTag(tag)), newTagged_(tagged)
	{
		const ActorRecord* record = WorldAccessor::Actors(world_).Record(ActorAccessor::GetEntity(actor).GetID());
		actor_ = record ? record->persistentID_ : 0;
	}

	/**
	* [JP]
	* 変えた後の状態にする。
	*
	* @brief やり直す
	*
	* [EN]
	* Sets the state after the change.
	*
	* @brief Redoes
	*/
	void ActorTagCommand::Redo()
	{
		Actor actor = WorldAccessor::Find(world_, actor_);
		if (!actor)
		{
			return;
		}

		if (newTagged_)
		{
			actor.AddTag(tag_);
		}
		else
		{
			actor.RemoveTag(tag_);
		}
	}

	/**
	* [JP]
	* 変える前の状態に戻す。
	*
	* @brief 元に戻す
	*
	* [EN]
	* Sets the state before the change.
	*
	* @brief Undoes
	*/
	void ActorTagCommand::Undo()
	{
		Actor actor = WorldAccessor::Find(world_, actor_);
		if (!actor)
		{
			return;
		}

		if (oldTagged_)
		{
			actor.AddTag(tag_);
		}
		else
		{
			actor.RemoveTag(tag_);
		}
	}
}

namespace SeedCore
{
	/**
	* [JP]
	* 今のレイヤーと、変えた後のレイヤーを覚える。
	*
	* @brief 操作を作る
	* @param world Actor があるワールド
	* @param actor レイヤーを変える Actor
	* @param layer 変えた後のレイヤーの名前
	* @note  レイヤーを変える前に呼ぶ
	*
	* [EN]
	* Remembers the current layer and the layer after the change.
	*
	* @brief Creates the operation
	* @param world The world the actor is in
	* @param actor The actor whose layer changes
	* @param layer The name of the layer after the change
	* @note  Call this before changing the layer
	*/
	ActorLayerCommand::ActorLayerCommand(World& world, Actor actor, const String& layer) : world_(world), oldLayer_(actor.LayerName()), newLayer_(layer)
	{
		const ActorRecord* record = WorldAccessor::Actors(world_).Record(ActorAccessor::GetEntity(actor).GetID());
		actor_ = record ? record->persistentID_ : 0;
	}

	/**
	* [JP]
	* 変えた後のレイヤーにする。
	*
	* @brief やり直す
	*
	* [EN]
	* Sets the layer after the change.
	*
	* @brief Redoes
	*/
	void ActorLayerCommand::Redo()
	{
		Actor actor = WorldAccessor::Find(world_, actor_);
		if (actor)
		{
			actor.Layer(newLayer_);
		}
	}

	/**
	* [JP]
	* 変える前のレイヤーに戻す。
	*
	* @brief 元に戻す
	*
	* [EN]
	* Sets the layer before the change.
	*
	* @brief Undoes
	*/
	void ActorLayerCommand::Undo()
	{
		Actor actor = WorldAccessor::Find(world_, actor_);
		if (actor)
		{
			actor.Layer(oldLayer_);
		}
	}
}

namespace SeedCore
{
	/**
	* [JP]
	* Actor と子孫全員の今の状態と、変えた後の状態を覚える。
	*
	* @brief 操作を作る
	* @param world  Actor があるワールド
	* @param actor  有効・無効を変える Actor
	* @param active 変えた後に有効にするなら true
	* @note  有効・無効を変える前に呼ぶ
	*
	* [EN]
	* Remembers the current state of the actor and all its descendants, and the state after the change.
	*
	* @brief Creates the operation
	* @param world  The world the actor is in
	* @param actor  The actor to turn on or off
	* @param active True to have it on after the change
	* @note  Call this before turning it on or off
	*/
	ActorActiveCommand::ActorActiveCommand(World& world, Actor actor, Bool active) : world_(world), newActive_(active)
	{
		ActorRegistry& actors = WorldAccessor::Actors(world_);
		const ActorRecord* record = actors.Record(ActorAccessor::GetEntity(actor).GetID());
		if (!record)
		{
			return;
		}
		actor_ = record->persistentID_;

		/// [JP] 自分と子孫を順にたどり、それぞれの今の状態を覚える
		/// [EN] Walk this actor and its descendants and remember each one's current state
		DynamicArray<Actor> pending;
		pending.push_back(actor);

		while (!pending.empty())
		{
			Actor current = pending.back();
			pending.pop_back();

			Entry entry;
			entry.id_ = actors.Record(ActorAccessor::GetEntity(current).GetID())->persistentID_;
			entry.oldActive_ = current.Active();
			entries_.push_back(entry);

			std::ranges::copy(current.Children(), std::back_inserter(pending));
		}
	}

	/**
	* [JP]
	* 変えた後の状態にする。子孫も同じになる。
	*
	* @brief やり直す
	*
	* [EN]
	* Sets the state after the change; the descendants follow.
	*
	* @brief Redoes
	*/
	void ActorActiveCommand::Redo()
	{
		Actor actor = WorldAccessor::Find(world_, actor_);
		if (actor)
		{
			actor.Active(newActive_);
		}
	}

	/**
	* [JP]
	* Actor と子孫全員を、それぞれ変える前の状態に戻す。
	*
	* @brief 元に戻す
	*
	* [EN]
	* Puts the actor and every descendant back to its own state before the change.
	*
	* @brief Undoes
	*/
	void ActorActiveCommand::Undo()
	{
		for (const Entry& entry : entries_)
		{
			Actor actor = WorldAccessor::Find(world_, entry.id_);
			if (!actor)
			{
				continue;
			}

			if (Active* component = actor.GetComponent<Active>())
			{
				component->active_ = entry.oldActive_;
			}
		}
	}
}
