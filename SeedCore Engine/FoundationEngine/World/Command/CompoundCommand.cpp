#include <FoundationEngine/World/Command/CompoundCommand.h>

namespace SeedCore
{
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
	void CompoundCommand::Add(ResourcePtr<Command> command)
	{
		commands_.push_back(std::move(command));
	}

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
	Bool CompoundCommand::Empty()const
	{
		return commands_.empty();
	}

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
	void CompoundCommand::Redo()
	{
		for (Size index = 0;index < commands_.size();++index)
		{
			commands_[index]->Redo();
		}
	}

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
	void CompoundCommand::Undo()
	{
		for (Size index = commands_.size();index > 0;--index)
		{
			commands_[index - 1]->Undo();
		}
	}
}
