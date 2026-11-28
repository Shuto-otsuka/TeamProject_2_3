#pragma once
#include <FoundationEngine/Time/FrameTimer.h>
#include <FoundationEngine/Time/TotalTimer.h>

namespace SeedCore
{
	class SEEDCORE_API WorldTimer
	{
	public:
		void Tick(Float delta);

		FrameTimer Frame()const;

		TotalTimer Total()const;

	private:
		Float delta_ = 0.0f;

		Double total_ = 0.0;
	};
}
