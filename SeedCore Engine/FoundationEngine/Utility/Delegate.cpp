#include <FoundationEngine/Utility/Delegate.h>

namespace SeedCore
{
	std::atomic<Uint64> DelegateHandle::next_ = 1;

	/**
	* [JP]
	* まだ使われていない番号で、有効な札を作る。
	* どのスレッドから呼んでもよい。
	*
	* @brief 新しい札を作る
	* @return 有効な札
	*
	* [EN]
	* Creates a valid ticket with a number not used yet.
	* Safe to call from any thread.
	*
	* @brief Creates a new ticket
	* @return A valid ticket
	*/
	DelegateHandle DelegateHandle::Generate()
	{
		DelegateHandle handle;
		handle.id_ = next_.fetch_add(1, std::memory_order_relaxed);
		return handle;
	}
}
