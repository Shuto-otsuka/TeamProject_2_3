#pragma once

namespace SeedCore
{
	/**
	* [JP]
	* 元に戻す・やり直しができる操作の、共通の形。
	* 操作ごとにこれを継承し、やり直しと元に戻すを書く。
	*
	* @brief 元に戻せる操作の土台
	*
	* [EN]
	* The common shape of an operation that can be undone and redone.
	* Each operation inherits from this and writes its redo and undo.
	*
	* @brief The base of an undoable operation
	*/
	class Command
	{
	public:
		virtual ~Command() = default;

		/**
		* [JP]
		* 操作を(もう一度)行う。
		*
		* @brief やり直す
		*
		* [EN]
		* Performs the operation (again).
		*
		* @brief Redoes
		*/
		virtual void Redo() = 0;

		/**
		* [JP]
		* 操作を行う前の状態に戻す。
		*
		* @brief 元に戻す
		*
		* [EN]
		* Puts things back to how they were before the operation.
		*
		* @brief Undoes
		*/
		virtual void Undo() = 0;
	};
}
