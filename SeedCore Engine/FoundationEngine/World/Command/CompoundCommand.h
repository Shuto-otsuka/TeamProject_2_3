#pragma once
#include <FoundationEngine/World/Command/Command.h>

namespace SeedCore
{
	/**
	* [JP]
	* いくつかの操作を、1つの操作としてまとめたもの。
	* まとめて行い、まとめて元に戻す。元に戻すときは入れた順の逆になる。
	*
	* @brief 操作のまとまり
	*
	* [EN]
	* Several operations bundled into one.
	* They are done together and undone together; undo goes in reverse order.
	*
	* @brief A bundle of operations
	*/
	class CompoundCommand : public Command
	{
	public:
		CompoundCommand() = default;

		CompoundCommand(const CompoundCommand&) = delete;
		CompoundCommand& operator=(const CompoundCommand&) = delete;
		CompoundCommand(CompoundCommand&&) = default;
		CompoundCommand& operator=(CompoundCommand&&) = default;

		/**
		* [JP]
		* まとまりの最後に操作を足す。
		*
		* @brief 操作を足す
		* @param command 足す操作
		*
		* [EN]
		* Adds an operation to the end of the bundle.
		*
		* @brief Adds an operation
		* @param command The operation to add
		*/
		SEEDCORE_API void Add(ResourcePtr<Command> command);

		/**
		* [JP]
		* まとまりに操作が1つもないかを調べる。
		*
		* @brief 空かどうか
		* @return 操作が1つもなければ true
		*
		* [EN]
		* Checks whether the bundle has no operations.
		*
		* @brief Whether it is empty
		* @return True if there are no operations
		*/
		SEEDCORE_API Bool Empty()const;

		/**
		* [JP]
		* 入れた順に、全部の操作をやり直す。
		*
		* @brief やり直す
		*
		* [EN]
		* Redoes every operation in the order they were added.
		*
		* @brief Redoes
		*/
		SEEDCORE_API void Redo()override;

		/**
		* [JP]
		* 入れた順の逆に、全部の操作を元に戻す。
		*
		* @brief 元に戻す
		*
		* [EN]
		* Undoes every operation in reverse order.
		*
		* @brief Undoes
		*/
		SEEDCORE_API void Undo()override;

	private:
		/// [JP] まとめた操作。入れた順に並ぶ
		/// [EN] The bundled operations, in the order they were added
		DynamicArray<ResourcePtr<Command>> commands_;
	};
}
