#include <FoundationEngine/Time/TimerView.h>
#include <FoundationEngine/Time/GameTimer.h>
#include <FoundationEngine/Time/WorldTimer.h>

namespace SeedCore
{
	template<TimerLike T>
	TimerView::TimerView(const T& timer) : timer_(&timer), frame_([](const void* source) { return static_cast<const T*>(source)->Frame(); }), total_([](const void* source) { return static_cast<const T*>(source)->Total(); })
	{
		/// No Code
	}

	template SEEDCORE_API TimerView::TimerView(const GameTimer& timer);

	template SEEDCORE_API TimerView::TimerView(const WorldTimer& timer);

	FrameTimer TimerView::Frame()const
	{
		return frame_(timer_);
	}

	TotalTimer TimerView::Total()const
	{
		return total_(timer_);
	}
}