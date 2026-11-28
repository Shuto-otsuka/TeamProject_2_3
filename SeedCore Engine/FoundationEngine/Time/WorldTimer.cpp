#include <FoundationEngine/Time/WorldTimer.h>

namespace SeedCore
{
	void WorldTimer::Tick(Float delta)
	{
		delta_ = delta;
		total_ += static_cast<Double>(delta);
	}

	FrameTimer WorldTimer::Frame()const
	{
		FrameTimer timer;
		timer.scaled_ = delta_;
		timer.unscaled_ = delta_;
		return timer;
	}

	TotalTimer WorldTimer::Total()const
	{
		TotalTimer timer;
		timer.scaled_ = static_cast<Float>(total_);
		timer.unscaled_ = static_cast<Float>(total_);
		return timer;
	}
}
