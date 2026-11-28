#pragma once
#include <FoundationEngine/World/Command/Command.h>
#include <FoundationEngine/World/ECS/Component/Component.h>
#include <FoundationEngine/World/ECS/Entity/Entity.h>

namespace SeedCore
{
	class World;

	/**
	* [JP]
	* コンポーネントの中の配列を変える操作の、共通の土台。
	* どの Actor の、どのコンポーネントの、どの配列の何番目かを持つ。
	*
	* @brief 配列を変える操作の土台
	*
	* [EN]
	* The common base of operations that change an array inside a component.
	* It holds which actor, which component, which array and which element.
	*
	* @brief The base of array-changing operations
	*/
	class ArrayFieldCommand : public Command
	{
	protected:
		/**
		* [JP]
		* 変える配列の場所を覚える。
		*
		* @brief 操作を作る
		* @param world       配列があるワールド
		* @param entity      配列を持つ Actor
		* @param componentID 配列を持つコンポーネントの種類
		* @param fieldName   配列のフィールドの名前
		* @param index       変える要素の番号
		*
		* [EN]
		* Remembers where the array to change is.
		*
		* @brief Creates the operation
		* @param world       The world that holds the array
		* @param entity      The actor that holds the array
		* @param componentID The kind of component that holds the array
		* @param fieldName   The name of the array field
		* @param index       The number of the element to change
		*/
		ArrayFieldCommand(World& world, Entity entity, ComponentID componentID, String fieldName, Size index);

	protected:
		/// [JP] 配列があるワールド
		/// [EN] The world that holds the array
		World& world_;

		/// [JP] 配列を持つ Actor
		/// [EN] The actor that holds the array
		Entity entity_;

		/// [JP] 配列を持つコンポーネントの種類
		/// [EN] The kind of component that holds the array
		ComponentID componentID_;

		/// [JP] 配列のフィールドの名前
		/// [EN] The name of the array field
		String fieldName_;

		/// [JP] 変える要素の番号
		/// [EN] The number of the element to change
		Size index_;
	};

	/**
	* [JP]
	* 配列の最後に、空の要素を1つ足す操作。
	*
	* @brief 配列に要素を足す操作
	*
	* [EN]
	* An operation that adds one empty element to the end of an array.
	*
	* @brief An operation that appends an element
	*/
	class ArrayAppendCommand : public ArrayFieldCommand
	{
	public:
		/**
		* [JP]
		* 足す配列と、足した要素の番号を覚える。
		*
		* @brief 操作を作る
		* @param world       配列があるワールド
		* @param entity      配列を持つ Actor
		* @param componentID 配列を持つコンポーネントの種類
		* @param fieldName   配列のフィールドの名前
		* @param index       足した要素の番号
		*
		* [EN]
		* Remembers the array and the number of the added element.
		*
		* @brief Creates the operation
		* @param world       The world that holds the array
		* @param entity      The actor that holds the array
		* @param componentID The kind of component that holds the array
		* @param fieldName   The name of the array field
		* @param index       The number of the added element
		*/
		SEEDCORE_API ArrayAppendCommand(World& world, Entity entity, ComponentID componentID, String fieldName, Size index);

		/**
		* [JP]
		* 配列の最後に要素を足す。
		*
		* @brief やり直す
		*
		* [EN]
		* Adds an element to the end of the array.
		*
		* @brief Redoes
		*/
		SEEDCORE_API void Redo()override;

		/**
		* [JP]
		* 足した要素を外す。
		*
		* @brief 元に戻す
		*
		* [EN]
		* Removes the added element.
		*
		* @brief Undoes
		*/
		SEEDCORE_API void Undo()override;
	};

	/**
	* [JP]
	* アセット ID の配列に、値を1つ足すか外す操作。
	* 外すときに元の値を覚えておき、元に戻すときに入れ直す。
	*
	* @brief アセット ID の配列を変える操作
	*
	* [EN]
	* An operation that adds or removes one value in an array of asset IDs.
	* When removing, it keeps the value so it can be put back on undo.
	*
	* @brief An operation that changes an asset ID array
	*/
	class PayloadArrayCommand : public ArrayFieldCommand
	{
	public:
		/**
		* [JP]
		* 変える配列と、足すか外す値を覚える。
		*
		* @brief 操作を作る
		* @param world       配列があるワールド
		* @param entity      配列を持つ Actor
		* @param componentID 配列を持つコンポーネントの種類
		* @param fieldName   配列のフィールドの名前
		* @param index       外す要素の番号
		* @param value       足すか外す値
		* @param add         足すなら true、外すなら false
		*
		* [EN]
		* Remembers the array and the value to add or remove.
		*
		* @brief Creates the operation
		* @param world       The world that holds the array
		* @param entity      The actor that holds the array
		* @param componentID The kind of component that holds the array
		* @param fieldName   The name of the array field
		* @param index       The number of the element to remove
		* @param value       The value to add or remove
		* @param add         True to add, false to remove
		*/
		SEEDCORE_API PayloadArrayCommand(World& world, Entity entity, ComponentID componentID, String fieldName, Size index, Int value, Bool add);

		/**
		* [JP]
		* 値を足す、または外す。
		*
		* @brief やり直す
		*
		* [EN]
		* Adds or removes the value.
		*
		* @brief Redoes
		*/
		SEEDCORE_API void Redo()override;

		/**
		* [JP]
		* やり直しと逆のことをする。足したなら外し、外したなら足す。
		*
		* @brief 元に戻す
		*
		* [EN]
		* Does the opposite of redo: removes what was added, adds what was removed.
		*
		* @brief Undoes
		*/
		SEEDCORE_API void Undo()override;

	private:
		/// [JP] 足すか外す値
		/// [EN] The value to add or remove
		Int value_;

		/// [JP] やり直しで足すなら true、外すなら false
		/// [EN] True if redo adds, false if it removes
		Bool add_;
	};
}
