#pragma once
#include <FoundationEngine/World/Command/Command.h>
#include <FoundationEngine/World/ECS/Component/Component.h>
#include <FoundationEngine/World/ECS/Entity/Entity.h>
#include <FoundationEngine/World/World.h>

namespace SeedCore
{
	/**
	* [JP]
	* コンポーネントの中の値を1つ書き換える操作。
	* コンポーネントの先頭から何バイト目かで、書き換える値を決める。
	*
	* @brief コンポーネントの値を書き換える操作
	*
	* [EN]
	* An operation that changes one value inside a component.
	* The value is chosen by its byte offset from the start of the component.
	*
	* @brief An operation that changes a component value
	*/
	template<typename T>
	class ComponentCommand : public Command
	{
	public:
		/**
		* [JP]
		* 書き換える場所と、前と後の値を覚える。
		*
		* @brief 操作を作る
		* @param world       値があるワールド
		* @param entity      値を持つ Actor
		* @param componentID 値を持つコンポーネントの種類
		* @param offset      コンポーネントの先頭から値までのバイト数
		* @param oldValue    書き換える前の値
		* @param newValue    書き換えた後の値
		*
		* [EN]
		* Remembers where to write and the values before and after.
		*
		* @brief Creates the operation
		* @param world       The world that holds the value
		* @param entity      The actor that holds the value
		* @param componentID The kind of component that holds the value
		* @param offset      Bytes from the start of the component to the value
		* @param oldValue    The value before the change
		* @param newValue    The value after the change
		*/
		ComponentCommand(World& world, Entity entity, ComponentID componentID, Size offset, const T& oldValue, const T& newValue) : world_(world), entity_(entity), componentID_(componentID), offset_(offset), oldValue_(oldValue), newValue_(newValue)
		{
			/// No Code
		}

		/**
		* [JP]
		* 書き換えた後の値を書く。
		*
		* @brief やり直す
		*
		* [EN]
		* Writes the value after the change.
		*
		* @brief Redoes
		*/
		void Redo()override
		{
			void* component = world_.GetComponent(entity_, componentID_);
			if (component)
			{
				*reinterpret_cast<T*>(static_cast<Uint8*>(component) + offset_) = newValue_;
			}
		}

		/**
		* [JP]
		* 書き換える前の値を書く。
		*
		* @brief 元に戻す
		*
		* [EN]
		* Writes the value before the change.
		*
		* @brief Undoes
		*/
		void Undo()override
		{
			void* component = world_.GetComponent(entity_, componentID_);
			if (component)
			{
				*reinterpret_cast<T*>(static_cast<Uint8*>(component) + offset_) = oldValue_;
			}
		}

	private:
		/// [JP] 値があるワールド
		/// [EN] The world that holds the value
		World& world_;

		/// [JP] 値を持つ Actor
		/// [EN] The actor that holds the value
		Entity entity_;

		/// [JP] 値を持つコンポーネントの種類
		/// [EN] The kind of component that holds the value
		ComponentID componentID_;

		/// [JP] コンポーネントの先頭から値までのバイト数
		/// [EN] Bytes from the start of the component to the value
		Size offset_;

		/// [JP] 書き換える前の値
		/// [EN] The value before the change
		T oldValue_;

		/// [JP] 書き換えた後の値
		/// [EN] The value after the change
		T newValue_;
	};

	/**
	* [JP]
	* ポインタの指す値を1つ書き換える操作。
	* コンポーネント以外の値(設定など)の書き換えに使う。
	*
	* @brief ポインタの先の値を書き換える操作
	* @note  ポインタの先は、操作が残っている間ずっと生きている必要がある
	*
	* [EN]
	* An operation that changes the value a pointer points to.
	* Used for values that are not in a component, such as settings.
	*
	* @brief An operation that changes a value through a pointer
	* @note  The pointed-to value must stay alive as long as the operation is kept
	*/
	template<typename T>
	class PointerCommand : public Command
	{
	public:
		/**
		* [JP]
		* 書き換える場所と、前と後の値を覚える。
		*
		* @brief 操作を作る
		* @param pointer  書き換える値を指すポインタ
		* @param oldValue 書き換える前の値
		* @param newValue 書き換えた後の値
		*
		* [EN]
		* Remembers where to write and the values before and after.
		*
		* @brief Creates the operation
		* @param pointer  A pointer to the value to change
		* @param oldValue The value before the change
		* @param newValue The value after the change
		*/
		PointerCommand(T* pointer, const T& oldValue, const T& newValue) : pointer_(pointer), oldValue_(oldValue), newValue_(newValue)
		{
			/// No Code
		}

		/**
		* [JP]
		* 書き換えた後の値を書く。
		*
		* @brief やり直す
		*
		* [EN]
		* Writes the value after the change.
		*
		* @brief Redoes
		*/
		void Redo()override
		{
			*pointer_ = newValue_;
		}

		/**
		* [JP]
		* 書き換える前の値を書く。
		*
		* @brief 元に戻す
		*
		* [EN]
		* Writes the value before the change.
		*
		* @brief Undoes
		*/
		void Undo()override
		{
			*pointer_ = oldValue_;
		}

	private:
		/// [JP] 書き換える値を指すポインタ
		/// [EN] A pointer to the value to change
		T* pointer_;

		/// [JP] 書き換える前の値
		/// [EN] The value before the change
		T oldValue_;

		/// [JP] 書き換えた後の値
		/// [EN] The value after the change
		T newValue_;
	};
}
