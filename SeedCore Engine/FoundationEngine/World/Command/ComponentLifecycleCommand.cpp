#include <FoundationEngine/World/Command/ComponentLifecycleCommand.h>
#include <FoundationEngine/World/Actor/ActorAccessor.h>
#include <FoundationEngine/World/ECS/Component/ComponentRegistry.h>
#include <FoundationEngine/World/World.h>
#include <FoundationEngine/World/WorldAccessor.h>

namespace SeedCore
{
	/**
	* [JP]
	* 付ける Actor とコンポーネントの種類を覚える。
	*
	* @brief 操作を作る
	* @param world       Actor があるワールド
	* @param actor       コンポーネントを付ける Actor
	* @param componentID 付けるコンポーネントの種類
	*
	* [EN]
	* Remembers the actor and the kind of component to add.
	*
	* @brief Creates the operation
	* @param world       The world the actor is in
	* @param actor       The actor to add the component to
	* @param componentID The kind of component to add
	*/
	ComponentAddCommand::ComponentAddCommand(World& world, Actor actor, ComponentID componentID) : world_(world), componentID_(componentID)
	{
		const ActorRecord* record = WorldAccessor::Actors(world_).Record(ActorAccessor::GetEntity(actor).GetID());
		actor_ = record ? record->persistentID_ : 0;
	}

	/**
	* [JP]
	* コンポーネントを付ける。
	*
	* @brief やり直す
	*
	* [EN]
	* Adds the component.
	*
	* @brief Redoes
	*/
	void ComponentAddCommand::Redo()
	{
		Actor actor = WorldAccessor::Find(world_, actor_);
		if (actor)
		{
			actor.AddComponent(componentID_);
		}
	}

	/**
	* [JP]
	* 付けたコンポーネントを外す。
	*
	* @brief 元に戻す
	*
	* [EN]
	* Removes the added component.
	*
	* @brief Undoes
	*/
	void ComponentAddCommand::Undo()
	{
		Actor actor = WorldAccessor::Find(world_, actor_);
		if (actor)
		{
			actor.RemoveComponent(componentID_);
		}
	}
}

namespace SeedCore
{
	/**
	* [JP]
	* 外す Actor とコンポーネントの種類、外す前の中身を覚える。
	*
	* @brief 操作を作る
	* @param world       Actor があるワールド
	* @param actor       コンポーネントを外す Actor
	* @param componentID 外すコンポーネントの種類
	* @note  コンポーネントを外す前に呼ぶ
	*
	* [EN]
	* Remembers the actor, the kind of component and its contents before removal.
	*
	* @brief Creates the operation
	* @param world       The world the actor is in
	* @param actor       The actor to remove the component from
	* @param componentID The kind of component to remove
	* @note  Call this before removing the component
	*/
	ComponentRemoveCommand::ComponentRemoveCommand(World& world, Actor actor, ComponentID componentID) : world_(world), componentID_(componentID)
	{
		const ActorRecord* record = WorldAccessor::Actors(world_).Record(ActorAccessor::GetEntity(actor).GetID());
		actor_ = record ? record->persistentID_ : 0;

		if (void* componentData = actor.GetComponent(componentID_))
		{
			blueprintComponent_ = BlueprintComponent::Capture(ComponentRegistry::Name(componentID_), componentData);
		}
	}

	/**
	* [JP]
	* コンポーネントを外す。
	*
	* @brief やり直す
	*
	* [EN]
	* Removes the component.
	*
	* @brief Redoes
	*/
	void ComponentRemoveCommand::Redo()
	{
		Actor actor = WorldAccessor::Find(world_, actor_);
		if (actor)
		{
			actor.RemoveComponent(componentID_);
		}
	}

	/**
	* [JP]
	* コンポーネントを付け直し、外す前の中身に戻す。
	*
	* @brief 元に戻す
	*
	* [EN]
	* Adds the component back and restores its contents from before.
	*
	* @brief Undoes
	*/
	void ComponentRemoveCommand::Undo()
	{
		Actor actor = WorldAccessor::Find(world_, actor_);
		if (!actor)
		{
			return;
		}

		actor.AddComponent(componentID_);
		if (void* componentData = actor.GetComponent(componentID_))
		{
			blueprintComponent_.Apply(componentData);
		}
	}
}
