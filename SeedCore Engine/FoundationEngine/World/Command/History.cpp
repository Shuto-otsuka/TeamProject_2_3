#include <FoundationEngine/World/Command/History.h>

namespace SeedCore
{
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
	void History::Push(ResourcePtr<Command> command)
	{
		redo_.clear();

		undo_.push_back(std::move(command));

		/// [JP] 上限を超えたら、一番古い操作を消す
		/// [EN] Past the limit, drop the oldest operation
		if (undo_.size() > maxDepth_)
		{
			undo_.erase(undo_.begin());
		}
	}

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
	void History::Redo()
	{
		if (redo_.empty())
		{
			return;
		}

		ResourcePtr<Command> command = std::move(redo_.back());
		redo_.pop_back();

		command->Redo();

		undo_.push_back(std::move(command));
	}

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
	void History::Undo()
	{
		if (undo_.empty())
		{
			return;
		}

		ResourcePtr<Command> command = std::move(undo_.back());
		undo_.pop_back();

		command->Undo();

		redo_.push_back(std::move(command));
	}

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
	void History::Clear()
	{
		redo_.clear();
		undo_.clear();
	}
}
