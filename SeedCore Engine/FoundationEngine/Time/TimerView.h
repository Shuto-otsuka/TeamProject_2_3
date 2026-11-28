#pragma once
#include <FoundationEngine/Time/FrameTimer.h>
#include <FoundationEngine/Time/TotalTimer.h>

namespace SeedCore
{
	template<typename T>
	concept TimerLike = requires(const T& timer)
	{
		{ timer.Frame() } -> std::same_as<FrameTimer>;
		{ timer.Total() } -> std::same_as<TotalTimer>;
	};

	class TimerView
	{
	public:
		template<TimerLike T>
		TimerView(const T& timer);

		SEEDCORE_API FrameTimer Frame()const;

		SEEDCORE_API TotalTimer Total()const;

	private:
		const void* timer_ = nullptr;

		FrameTimer(*frame_)(const void*) = nullptr;

		TotalTimer(*total_)(const void*) = nullptr;
	};
}