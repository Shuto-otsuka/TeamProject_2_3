#pragma once
#include <FoundationEngine/World/ECS/Entity/Entity.h>
#include <FoundationEngine/Utility/FlatMap.h>

namespace SeedCore
{
	class World;
	class CommandBuffer;
	class TimerView;

	class LifetimeSystem
	{
	public:
		void Execute(World& world, TimerView timer, CommandBuffer& cmd);

		void Reset();

	private:
		FlatMap<EntityID, Float> remaining_;
	};
}
