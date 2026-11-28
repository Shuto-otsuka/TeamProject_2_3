#pragma once
#include <FoundationEngine/World/Command/Command.h>
#include <FoundationEngine/World/ECS/Component/Position.h>
#include <FoundationEngine/World/ECS/Component/Rotation.h>
#include <FoundationEngine/World/ECS/Component/Scale.h>
#include <FoundationEngine/World/World.h>
#include <FoundationEngine/Resource/Blueprint/BlueprintNode.h>

namespace SeedCore
{
	class ResourceCache;

	/**
	* [JP]
	* Actor を作る操作。作った Actor とその子孫を覚えておき、元に戻すと消す。
	* ActorDeleteCommand とちょうど逆のことをする。
	*
	* @brief Actor を作る操作
	*
	* [EN]
	* An operation that creates an actor. It remembers the created actor and its descendants, and destroys them on undo.
	* It does exactly the opposite of ActorDeleteCommand.
	*
	* @brief An operation that creates an actor
	*/
	class ActorCreateCommand : public Command
	{
	public:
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
		SEEDCORE_API ActorCreateCommand(World& world, ResourceCache& cache, Actor actor);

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
		SEEDCORE_API void Redo()override;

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
		SEEDCORE_API void Undo()override;

	private:
		/// [JP] Actor が入っているワールド
		/// [EN] The world the actor is in
		World& world_;

		/// [JP] Actor を作り直すときに使うリソース
		/// [EN] The resources used to rebuild the actor
		ResourceCache& cache_;

		/// [JP] 作った Actor と子孫の中身。先頭が作った Actor
		/// [EN] The contents of the created actor and its descendants; the first one is the created actor
		DynamicArray<BlueprintNode> nodes_;

		/// [JP] 親の persistentID。ルートなら 0
		/// [EN] The parent's persistentID; 0 at the root
		Uint32 parent_ = 0;

		/// [JP] すぐ前の兄弟の persistentID。先頭なら 0
		/// [EN] The persistentID of the sibling just before; 0 when first
		Uint32 previous_ = 0;
	};

	/**
	* [JP]
	* Actor を消す操作。子も一緒に消すか、子を残すかを選べる。
	* ActorCreateCommand とちょうど逆のことをする。
	*
	* @brief Actor を消す操作
	*
	* [EN]
	* An operation that destroys an actor. Its children can be destroyed with it or kept.
	* It does exactly the opposite of ActorCreateCommand.
	*
	* @brief An operation that destroys an actor
	*/
	class ActorDeleteCommand : public Command
	{
	public:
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
		SEEDCORE_API ActorDeleteCommand(World& world, ResourceCache& cache, Actor actor, World::DestroyFlag flag);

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
		SEEDCORE_API void Redo()override;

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
		SEEDCORE_API void Undo()override;

	private:
		/**
		* [JP]
		* 子を残して消したときに、付け直す子1つ分。
		*
		* @brief 付け直す子
		*
		* [EN]
		* One child to reattach after the actor was destroyed with its children kept.
		*
		* @brief A child to reattach
		*/
		struct Child
		{
			/// [JP] 子の persistentID
			/// [EN] The child's persistentID
			Uint32 id_ = 0;

			/// [JP] 消す前の位置
			/// [EN] The position before the destroy
			Position position_;

			/// [JP] 消す前の回転
			/// [EN] The rotation before the destroy
			Rotation rotation_;

			/// [JP] 消す前の大きさ
			/// [EN] The scale before the destroy
			Scale scale_;
		};

		/// [JP] Actor が入っているワールド
		/// [EN] The world the actor is in
		World& world_;

		/// [JP] Actor を作り直すときに使うリソース
		/// [EN] The resources used to rebuild the actor
		ResourceCache& cache_;

		/// [JP] 消した Actor の中身。子も消すときは子孫も入る。先頭が消した Actor
		/// [EN] The contents of the destroyed actor, plus its descendants when they are destroyed too; the first one is the destroyed actor
		DynamicArray<BlueprintNode> nodes_;

		/// [JP] 親の persistentID。ルートなら 0
		/// [EN] The parent's persistentID; 0 at the root
		Uint32 parent_ = 0;

		/// [JP] すぐ前の兄弟の persistentID。先頭なら 0
		/// [EN] The persistentID of the sibling just before; 0 when first
		Uint32 previous_ = 0;

		/// [JP] 子も一緒に消すか、子を残すか
		/// [EN] Whether the children are destroyed too or kept
		World::DestroyFlag flag_ = World::DestroyFlag::Companion;

		/// [JP] 子を残して消したときに、付け直す子
		/// [EN] The children to reattach when they were kept
		DynamicArray<Child> children_;
	};

	/**
	* [JP]
	* Actor の親を付け替える操作。前と後の親と、並びの位置を覚える。
	*
	* @brief 親を付け替える操作
	*
	* [EN]
	* An operation that changes an actor's parent. It remembers the old and new parents and sibling positions.
	*
	* @brief An operation that changes the parent
	*/
	class ActorReparentCommand : public Command
	{
	public:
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
		SEEDCORE_API ActorReparentCommand(World& world, Actor actor, Actor parent);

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
		SEEDCORE_API void Redo()override;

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
		SEEDCORE_API void Undo()override;

	private:
		/// [JP] Actor が入っているワールド
		/// [EN] The world the actor is in
		World& world_;

		/// [JP] 付け替える Actor の persistentID
		/// [EN] The persistentID of the actor that moves
		Uint32 actor_ = 0;

		/// [JP] 前の親の persistentID。ルートなら 0
		/// [EN] The old parent's persistentID; 0 at the root
		Uint32 oldParent_ = 0;

		/// [JP] 新しい親の persistentID。ルートなら 0
		/// [EN] The new parent's persistentID; 0 at the root
		Uint32 newParent_ = 0;

		/// [JP] 前の位置で、すぐ前にいた兄弟の persistentID。先頭なら 0
		/// [EN] The sibling just before it at the old position; 0 when first
		Uint32 oldPrevious_ = 0;

		/// [JP] 新しい位置で、すぐ前に来る兄弟の persistentID。先頭なら 0
		/// [EN] The sibling just before it at the new position; 0 when first
		Uint32 newPrevious_ = 0;
	};

	/**
	* [JP]
	* Actor にタグを付ける・外す操作。前に付いていたかと、後で付けるかを覚える。
	*
	* @brief タグを付け外す操作
	*
	* [EN]
	* An operation that adds or removes a tag on an actor. It remembers whether the tag was on before and whether it is on after.
	*
	* @brief An operation that adds or removes a tag
	*/
	class ActorTagCommand : public Command
	{
	public:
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
		SEEDCORE_API ActorTagCommand(World& world, Actor actor, const String& tag, Bool tagged);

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
		SEEDCORE_API void Redo()override;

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
		SEEDCORE_API void Undo()override;

	private:
		/// [JP] Actor が入っているワールド
		/// [EN] The world the actor is in
		World& world_;

		/// [JP] タグを変える Actor の persistentID
		/// [EN] The persistentID of the actor whose tag changes
		Uint32 actor_ = 0;

		/// [JP] 変えるタグ
		/// [EN] The tag to change
		String tag_;

		/// [JP] 変える前にタグが付いていたか
		/// [EN] Whether the tag was on before the change
		Bool oldTagged_ = false;

		/// [JP] 変えた後にタグを付けておくか
		/// [EN] Whether the tag is on after the change
		Bool newTagged_ = false;
	};

	/**
	* [JP]
	* Actor のレイヤーを変える操作。前と後のレイヤーを覚える。
	*
	* @brief レイヤーを変える操作
	*
	* [EN]
	* An operation that changes an actor's layer. It remembers the old and new layers.
	*
	* @brief An operation that changes the layer
	*/
	class ActorLayerCommand : public Command
	{
	public:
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
		SEEDCORE_API ActorLayerCommand(World& world, Actor actor, const String& layer);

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
		SEEDCORE_API void Redo()override;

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
		SEEDCORE_API void Undo()override;

	private:
		/// [JP] Actor が入っているワールド
		/// [EN] The world the actor is in
		World& world_;

		/// [JP] レイヤーを変える Actor の persistentID
		/// [EN] The persistentID of the actor whose layer changes
		Uint32 actor_ = 0;

		/// [JP] 変える前のレイヤーの名前
		/// [EN] The name of the layer before the change
		String oldLayer_;

		/// [JP] 変えた後のレイヤーの名前
		/// [EN] The name of the layer after the change
		String newLayer_;
	};

	/**
	* [JP]
	* Actor の有効・無効を変える操作。子孫も一緒に変わるので、全員の前の状態を覚える。
	*
	* @brief 有効・無効を変える操作
	*
	* [EN]
	* An operation that turns an actor on or off. Its descendants change too, so it remembers everyone's previous state.
	*
	* @brief An operation that turns an actor on or off
	*/
	class ActorActiveCommand : public Command
	{
	public:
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
		SEEDCORE_API ActorActiveCommand(World& world, Actor actor, Bool active);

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
		SEEDCORE_API void Redo()override;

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
		SEEDCORE_API void Undo()override;

	private:
		/**
		* [JP]
		* 変える前の状態1つ分。
		*
		* @brief 前の状態1つ分
		*
		* [EN]
		* One previous state.
		*
		* @brief One previous state
		*/
		struct Entry
		{
			/// [JP] Actor の persistentID
			/// [EN] The actor's persistentID
			Uint32 id_ = 0;

			/// [JP] 変える前に有効だったか
			/// [EN] Whether it was on before the change
			Bool oldActive_ = true;
		};

		/// [JP] Actor が入っているワールド
		/// [EN] The world the actor is in
		World& world_;

		/// [JP] 有効・無効を変える Actor の persistentID
		/// [EN] The persistentID of the actor to turn on or off
		Uint32 actor_ = 0;

		/// [JP] 変えた後に有効にするか
		/// [EN] Whether it is on after the change
		Bool newActive_ = true;

		/// [JP] Actor と子孫全員の、変える前の状態
		/// [EN] The previous state of the actor and every descendant
		DynamicArray<Entry> entries_;
	};
}
