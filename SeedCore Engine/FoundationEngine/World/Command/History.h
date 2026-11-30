#pragma once
#include <FoundationEngine/World/Command/Command.h>

namespace SeedCore
{
	/**
	* [JP]
	* エディタの操作を覚えておき、元に戻したりやり直したりする係。
	* 覚えておける数には上限があり、古いものから消える。
	*
	* @brief 元に戻す・やり直しの履歴
	*
	* [EN]
	* Remembers editor operations so they can be undone and redone.
	* There is a limit on how many it keeps; the oldest ones are dropped first.
	*
	* @brief The undo / redo history
	*/
	class History
	{
	public:
		History() = default;

		History(const History&) = delete;
		History& operator=(const History&) = delete;
		History(History&&) = default;
		History& operator=(History&&) = default;

		/**
		* [JP]
		* 終わったばかりの操作を履歴に積む。
		* やり直しの履歴はここで空になる。
		*
		* @brief 操作を履歴に積む
		* @param command 積む操作
		* @note  操作そのものは、積む前に済ませておく
		*
		* [EN]
		* Pushes an operation that has just been done onto the history.
		* The redo history is cleared here.
		*
		* @brief Pushes an operation onto the history
		* @param command The operation to push
		* @note  Perform the operation itself before pushing it
		*/
		SEEDCORE_API void Push(ResourcePtr<Command> command);

		/**
		* [JP]
		* 元に戻した操作を、もう一度行う。
		*
		* @brief やり直す
		*
		* [EN]
		* Performs the last undone operation again.
		*
		* @brief Redoes
		*/
		SEEDCORE_API void Redo();

		/**
		* [JP]
		* 最後に行った操作を、元に戻す。
		*
		* @brief 元に戻す
		*
		* [EN]
		* Takes back the last operation.
		*
		* @brief Undoes
		*/
		SEEDCORE_API void Undo();

		/**
		* [JP]
		* 履歴を全部消す。
		*
		* @brief 履歴を消す
		*
		* [EN]
		* Clears the whole history.
		*
		* @brief Clears the history
		*/
		SEEDCORE_API void Clear();

	private:
		/// [JP] 覚えておける操作の数
		/// [EN] How many operations can be kept
		SC_CONSTEX Size maxDepth_ = 100;

		/// [JP] やり直せる操作。最後に入れたものが一番新しい
		/// [EN] Operations that can be redone; the last one is the newest
		DynamicArray<ResourcePtr<Command>> redo_;

		/// [JP] 元に戻せる操作。最後に入れたものが一番新しい
		/// [EN] Operations that can be undone; the last one is the newest
		DynamicArray<ResourcePtr<Command>> undo_;
	};
}
