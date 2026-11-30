#pragma once
#include <FoundationEngine/World/Actor/Actor.h>
#include <FoundationEngine/World/Command/Command.h>
#include <FoundationEngine/World/ECS/Component/Component.h>
#include <FoundationEngine/Resource/Blueprint/BlueprintComponent.h>

namespace SeedCore
{
	class World;

	/**
	* [JP]
	* Actor にコンポーネントを付ける操作。
	* ComponentRemoveCommand とちょうど逆のことをする。
	*
	* @brief コンポーネントを付ける操作
	*
	* [EN]
	* An operation that adds a component to an actor.
	* It does exactly the opposite of ComponentRemoveCommand.
	*
	* @brief An operation that adds a component
	*/
	class ComponentAddCommand : public Command
	{
	public:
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
		SEEDCORE_API ComponentAddCommand(World& world, Actor actor, ComponentID componentID);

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
		SEEDCORE_API void Redo()override;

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
		SEEDCORE_API void Undo()override;

	private:
		/// [JP] Actor が入っているワールド
		/// [EN] The world the actor is in
		World& world_;

		/// [JP] コンポーネントを付ける Actor の persistentID
		/// [EN] The persistentID of the actor to add the component to
		Uint32 actor_ = 0;

		/// [JP] 付けるコンポーネントの種類
		/// [EN] The kind of component to add
		ComponentID componentID_ = nullptr;
	};

	/**
	* [JP]
	* Actor からコンポーネントを外す操作。外す前の中身を覚えておき、元に戻すと付け直す。
	* ComponentAddCommand とちょうど逆のことをする。
	*
	* @brief コンポーネントを外す操作
	*
	* [EN]
	* An operation that removes a component from an actor. It keeps the contents from before, and adds it back on undo.
	* It does exactly the opposite of ComponentAddCommand.
	*
	* @brief An operation that removes a component
	*/
	class ComponentRemoveCommand : public Command
	{
	public:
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
		SEEDCORE_API ComponentRemoveCommand(World& world, Actor actor, ComponentID componentID);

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
		SEEDCORE_API void Redo()override;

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
		SEEDCORE_API void Undo()override;

	private:
		/// [JP] Actor が入っているワールド
		/// [EN] The world the actor is in
		World& world_;

		/// [JP] コンポーネントを外す Actor の persistentID
		/// [EN] The persistentID of the actor to remove the component from
		Uint32 actor_ = 0;

		/// [JP] 外すコンポーネントの種類
		/// [EN] The kind of component to remove
		ComponentID componentID_ = nullptr;

		/// [JP] 外す前のコンポーネントの中身
		/// [EN] The component's contents before removal
		BlueprintComponent blueprintComponent_;
	};
}
