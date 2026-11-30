#pragma once

namespace SeedCore
{
	class EffectResource;
	class EffekseerResource;
	class TimerView;
	class World;

	class EffectSystem
	{
	public:
		void Execute(World& world, TimerView timer, EffectResource& effectResource, EffekseerResource& effekseerResource);
	};
}