#include <FoundationEngine/World/Command/ArrayFieldCommand.h>
#include <FoundationEngine/Reflection/ReflectionRegistry.h>
#include <FoundationEngine/World/ECS/Component/ComponentRegistry.h>
#include <FoundationEngine/World/World.h>

namespace SeedCore
{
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
	ArrayFieldCommand::ArrayFieldCommand(World& world, Entity entity, ComponentID componentID, String fieldName, Size index) : world_(world), entity_(entity), componentID_(componentID), fieldName_(fieldName), index_(index)
	{
		/// No Code
	}
}

namespace SeedCore
{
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
	ArrayAppendCommand::ArrayAppendCommand(World& world, Entity entity, ComponentID componentID, String fieldName, Size index) : ArrayFieldCommand(world, entity, componentID, fieldName, index)
	{
		/// No Code
	}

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
	void ArrayAppendCommand::Redo()
	{
		void* component = world_.GetComponent(entity_, componentID_);
		if (!component)
		{
			return;
		}

		/// [JP] コンポーネントのフィールド一覧から、変える配列を探す
		/// [EN] Look up the array to change in the component's field list
		auto& registry = ReflectionRegistry::GetRegistry();
		auto reflector = registry.find(ComponentRegistry::Name(componentID_));
		if (reflector == registry.end())
		{
			return;
		}

		DynamicArray<FieldInfo> fields;
		reflector->second(component, fields);

		for (const FieldInfo& field : fields)
		{
			if (field.name_ == fieldName_ && field.array_.add_)
			{
				field.array_.add_();
				return;
			}
		}
	}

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
	void ArrayAppendCommand::Undo()
	{
		void* component = world_.GetComponent(entity_, componentID_);
		if (!component)
		{
			return;
		}

		/// [JP] コンポーネントのフィールド一覧から、変える配列を探す
		/// [EN] Look up the array to change in the component's field list
		auto& registry = ReflectionRegistry::GetRegistry();
		auto reflector = registry.find(ComponentRegistry::Name(componentID_));
		if (reflector == registry.end())
		{
			return;
		}

		DynamicArray<FieldInfo> fields;
		reflector->second(component, fields);

		for (const FieldInfo& field : fields)
		{
			if (field.name_ == fieldName_ && field.array_.remove_)
			{
				field.array_.remove_(index_);
				return;
			}
		}
	}
}

namespace SeedCore
{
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
	PayloadArrayCommand::PayloadArrayCommand(World& world, Entity entity, ComponentID componentID, String fieldName, Size index, Int value, Bool add) : ArrayFieldCommand(world, entity, componentID, fieldName, index), value_(value), add_(add)
	{
		/// No Code
	}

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
	void PayloadArrayCommand::Redo()
	{
		Bool add = add_;

		void* component = world_.GetComponent(entity_, componentID_);
		if (!component)
		{
			return;
		}

		/// [JP] コンポーネントのフィールド一覧から、変える配列を探す
		/// [EN] Look up the array to change in the component's field list
		auto& registry = ReflectionRegistry::GetRegistry();
		auto reflector = registry.find(ComponentRegistry::Name(componentID_));
		if (reflector == registry.end())
		{
			return;
		}

		DynamicArray<FieldInfo> fields;
		reflector->second(component, fields);

		for (const FieldInfo& field : fields)
		{
			if (field.name_ != fieldName_ || !field.array_.add_)
			{
				continue;
			}

			/// [JP] 足すときは最後に足して値を入れ、外すときは番号の要素を外す
			/// [EN] To add, append and write the value; to remove, remove the element at the number
			if (add)
			{
				field.array_.add_();
				if (field.array_.lastPtr_)
				{
					if (void* element = field.array_.lastPtr_())
					{
						*static_cast<Int*>(element) = value_;
					}
				}
			}
			else if (field.array_.remove_)
			{
				field.array_.remove_(index_);
			}
			return;
		}
	}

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
	void PayloadArrayCommand::Undo()
	{
		Bool add = !add_;

		void* component = world_.GetComponent(entity_, componentID_);
		if (!component)
		{
			return;
		}

		/// [JP] コンポーネントのフィールド一覧から、変える配列を探す
		/// [EN] Look up the array to change in the component's field list
		auto& registry = ReflectionRegistry::GetRegistry();
		auto reflector = registry.find(ComponentRegistry::Name(componentID_));
		if (reflector == registry.end())
		{
			return;
		}

		DynamicArray<FieldInfo> fields;
		reflector->second(component, fields);

		for (const FieldInfo& field : fields)
		{
			if (field.name_ != fieldName_ || !field.array_.add_)
			{
				continue;
			}

			/// [JP] 足すときは最後に足して値を入れ、外すときは番号の要素を外す
			/// [EN] To add, append and write the value; to remove, remove the element at the number
			if (add)
			{
				field.array_.add_();
				if (field.array_.lastPtr_)
				{
					if (void* element = field.array_.lastPtr_())
					{
						*static_cast<Int*>(element) = value_;
					}
				}
			}
			else if (field.array_.remove_)
			{
				field.array_.remove_(index_);
			}
			return;
		}
	}
}
