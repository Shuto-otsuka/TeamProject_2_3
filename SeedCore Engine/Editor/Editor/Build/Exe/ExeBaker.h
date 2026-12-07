#pragma once

namespace SeedCore
{
	class ExeProgress;
	class ResourceCache;

	class ExeBaker
	{
	public:
		void Collect(ResourceCache& resourceCache);

		NODISCARD Bool Bake(ResourceCache& resourceCache, ExeProgress& progress, std::string& log);

		void Reload(ResourceCache& resourceCache);

	private:
		DynamicArray<Uint32> targets_;

		DynamicArray<Uint32> overwritten_;

		Size index_ = 0;
	};
}