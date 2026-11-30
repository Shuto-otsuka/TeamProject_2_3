#include <FoundationEngine/World/Command/CommandBuffer.h>
#include <FoundationEngine/Resource/Prefab/PrefabBlueprint.h>
#include <FoundationEngine/Resource/Prefab/PrefabPool.h>
#include <FoundationEngine/Resource/ResourceCache.h>
#include <FoundationEngine/Utility/Handle.h>
#include <FoundationEngine/World/Actor/Actor.h>
#include <FoundationEngine/World/Actor/ActorAccessor.h>
#include <FoundationEngine/World/ECS/Component/Position.h>
#include <FoundationEngine/World/ECS/Component/Transform.h>
#include <FoundationEngine/World/World.h>
#include <FoundationEngine/World/WorldAccessor.h>

namespace SeedCore
{
	/**
	* [JP]
	* プレハブから Actor を作る予定をためる。
	*
	* @brief プレハブから作る予定をためる
	* @param assetID  作るプレハブのアセット ID
	* @param position 作る場所
	* @param parent   親にする Actor。仮の ID でもよい
	* @return 作られる Actor の仮の ID
	* @note  本物の ID は Flush の後に Resolved で受け取る
	*
	* [EN]
	* Queues the creation of an actor from a prefab.
	*
	* @brief Queues a prefab spawn
	* @param assetID  Asset ID of the prefab to create
	* @param position Where to create it
	* @param parent   The actor to use as parent; may be a temporary ID
	* @return The temporary ID of the actor to be created
	* @note  Get the real ID with Resolved after Flush
	*/
	EntityID CommandBuffer::SpawnPrefab(Uint32 assetID, const Vector3& position, EntityID parent)
	{
		EntityID provisional = EntityID{ provisionalCount_++, provisionalGeneration_ };

		Command command;
		command.kind_ = Kind::SpawnPrefab;
		command.target_ = provisional;
		command.parent_ = parent;
		command.assetID_ = assetID;
		command.position_ = position;
		commands_.push_back(command);

		return provisional;
	}

	/**
	* [JP]
	* Actor を消す予定をためる。子も一緒に消える。
	*
	* @brief 消す予定をためる
	* @param id 消す Actor。仮の ID でもよい
	*
	* [EN]
	* Queues the destruction of an actor. Its children are destroyed with it.
	*
	* @brief Queues a destroy
	* @param id The actor to destroy; may be a temporary ID
	*/
	void CommandBuffer::DestroyEntity(EntityID id)
	{
		Command command;
		command.kind_ = Kind::DestroyEntity;
		command.target_ = id;
		commands_.push_back(command);
	}

	/**
	* [JP]
	* コンポーネントを付ける予定をためる。値はここで写し取っておく。
	*
	* @brief コンポーネントを付ける予定をためる
	* @param id          付ける Actor。仮の ID でもよい
	* @param componentID 付けるコンポーネントの種類
	* @param source      付けるコンポーネントの値
	*
	* [EN]
	* Queues adding a component. The value is copied here.
	*
	* @brief Queues a component add
	* @param id          The actor to add it to; may be a temporary ID
	* @param componentID The kind of component to add
	* @param source      The value of the component to add
	*/
	void CommandBuffer::AddComponent(EntityID id, ComponentID componentID, const void* source)
	{
		/// [JP] 値の大きさぶんの区切りを足して、そこへ値を写す
		/// [EN] Add enough blocks for the value and copy the value into them
		const ComponentMetadata& meta = ComponentRegistry::Get(componentID);

		Size cellCount = (meta.size_ + sizeof(BlobCell) - 1) / sizeof(BlobCell);
		Size cellOffset = blob_.size();
		blob_.resize(blob_.size() + cellCount);
		meta.copy_(blob_.data() + cellOffset, source);

		Command command;
		command.kind_ = Kind::AddComponent;
		command.target_ = id;
		command.componentID_ = componentID;
		command.dataOffset_ = cellOffset;
		commands_.push_back(command);
	}

	/**
	* [JP]
	* コンポーネントを外す予定をためる。
	*
	* @brief コンポーネントを外す予定をためる
	* @param id          外す Actor。仮の ID でもよい
	* @param componentID 外すコンポーネントの種類
	*
	* [EN]
	* Queues removing a component.
	*
	* @brief Queues a component remove
	* @param id          The actor to remove it from; may be a temporary ID
	* @param componentID The kind of component to remove
	*/
	void CommandBuffer::RemoveComponent(EntityID id, ComponentID componentID)
	{
		Command command;
		command.kind_ = Kind::RemoveComponent;
		command.target_ = id;
		command.componentID_ = componentID;
		commands_.push_back(command);
	}

	/**
	* [JP]
	* ためている予定がないかを調べる。
	*
	* @brief 空かどうか
	* @return 予定が1つもなければ true
	*
	* [EN]
	* Checks whether there are no pending changes.
	*
	* @brief Whether it is empty
	* @return True if nothing is queued
	*/
	Bool CommandBuffer::Empty()const
	{
		return commands_.empty();
	}

	/**
	* [JP]
	* ためた予定を、入れた順にワールドへ行う。
	* 作った Actor の本物の ID は、ここで仮の ID と結び付けられる。
	*
	* @brief ためた予定を行う
	* @param world 変更するワールド
	* @param cache プレハブを読み込むリソース
	* @note  Query で回している最中には呼ばない
	*
	* [EN]
	* Applies the queued changes to the world in the order they were added.
	* The real IDs of the created actors are linked to their temporary IDs here.
	*
	* @brief Applies the queued changes
	* @param world The world to change
	* @param cache The resources prefabs are loaded from
	* @note  Do not call this while a Query is running
	*/
	void CommandBuffer::Flush(World& world, ResourceCache& cache)
	{
		for (const Command& command : commands_)
		{
			/// [JP] 仮の ID は、すでに作られた本物の ID に置き換える
			/// [EN] Replace a temporary ID with the real ID that was already created
			EntityID target = command.target_;
			if (Provisional(target))
			{
				auto it = resolved_.find(target.index_);
				target = (it != resolved_.end()) ? it->second : EntityID{};
			}

			switch (command.kind_)
			{
			case Kind::SpawnPrefab:
			{
				/// [JP] 親も仮の ID なら、本物の ID に置き換える
				/// [EN] If the parent is a temporary ID too, replace it with the real ID
				EntityID parentID = command.parent_;
				if (Provisional(parentID))
				{
					auto it = resolved_.find(parentID.index_);
					parentID = (it != resolved_.end()) ? it->second : EntityID{};
				}

				Actor parent = (parentID != EntityID{}) ? WorldAccessor::Make(world, parentID) : Actor();

				Handle<PrefabBlueprint> handle = cache.Prefabs().Load(command.assetID_, cache);
				PrefabBlueprint* prefab = cache.Prefabs().Get(handle);
				if (prefab == nullptr)
				{
					break;
				}

				/// [JP] プレハブから作り、仮の ID と本物の ID を結び付ける
				/// [EN] Create it from the prefab and link the temporary ID to the real one
				Actor spawned = prefab->Instantiate(world, cache, parent, command.assetID_);
				if (!spawned)
				{
					break;
				}

				resolved_[command.target_.index_] = ActorAccessor::GetEntity(spawned).GetID();

				Position* position = spawned.GetComponent<Position>();
				if (position != nullptr)
				{
					Transform::Vector(*position, command.position_);
				}
				break;
			}
			case Kind::DestroyEntity:
			{
				if (target == EntityID{})
				{
					break;
				}

				Actor actor = WorldAccessor::Make(world, target);
				if (actor)
				{
					world.DestroyActor(actor);
				}
				break;
			}
			case Kind::AddComponent:
			{
				if (target == EntityID{})
				{
					break;
				}

				/// [JP] 付けたコンポーネントの中身を、写しておいた値に置き換える
				/// [EN] Replace the added component's contents with the copied value
				const ComponentMetadata& meta = ComponentRegistry::Get(command.componentID_);
				Entity entity(Handle<Entity>{ target.index_, target.generation_ });

				world.AddComponent(entity, command.componentID_);

				void* destination = world.GetComponent(entity, command.componentID_);
				if (destination != nullptr)
				{
					void* recorded = blob_.data() + command.dataOffset_;
					meta.destruct_(destination);
					meta.copy_(destination, recorded);
				}
				break;
			}
			case Kind::RemoveComponent:
			{
				if (target == EntityID{})
				{
					break;
				}

				world.RemoveComponent(Entity(Handle<Entity>{ target.index_, target.generation_ }), command.componentID_);
				break;
			}
			}
		}

		/// [JP] 写しておいた値を片付けて、ためた予定を空にする
		/// [EN] Clean up the copied values and empty the queue
		for (const Command& command : commands_)
		{
			if (command.kind_ == Kind::AddComponent)
			{
				const ComponentMetadata& meta = ComponentRegistry::Get(command.componentID_);
				meta.destruct_(blob_.data() + command.dataOffset_);
			}
		}

		commands_.clear();
		blob_.clear();
		provisionalCount_ = 0;
	}

	/**
	* [JP]
	* 仮の ID から、Flush で作られた本物の ID を受け取る。
	*
	* @brief 本物の ID を受け取る
	* @param provisional 仮の ID
	* @return 本物の ID。まだ作られていなければ空の ID
	*
	* [EN]
	* Gets the real ID that Flush created for a temporary ID.
	*
	* @brief Gets the real ID
	* @param provisional The temporary ID
	* @return The real ID, or an empty ID if it has not been created yet
	*/
	EntityID CommandBuffer::Resolved(EntityID provisional)const
	{
		if (!Provisional(provisional))
		{
			return EntityID{};
		}

		auto it = resolved_.find(provisional.index_);
		return (it != resolved_.end()) ? it->second : EntityID{};
	}

	/**
	* [JP]
	* ためた予定と、仮の ID の結び付きを全部消す。
	*
	* @brief 全部消す
	*
	* [EN]
	* Clears every queued change and every temporary-ID link.
	*
	* @brief Clears everything
	*/
	void CommandBuffer::Clear()
	{
		commands_.clear();
		blob_.clear();
		resolved_.clear();
		provisionalCount_ = 0;
	}

	/**
	* [JP]
	* ID が仮の ID かどうかを調べる。
	*
	* @brief 仮の ID かどうか
	* @param id 調べる ID
	* @return 仮の ID なら true
	*
	* [EN]
	* Checks whether an ID is a temporary ID.
	*
	* @brief Whether it is a temporary ID
	* @param id The ID to check
	* @return True if it is a temporary ID
	*/
	Bool CommandBuffer::Provisional(EntityID id)
	{
		return id.generation_ == provisionalGeneration_;
	}
}
