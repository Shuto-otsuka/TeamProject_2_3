#pragma once

namespace SeedCore
{
	class ExeProgress;

	class ExePackager
	{
	public:
		NODISCARD Bool Package(ExeProgress& progress, std::string& log, DynamicArray<std::string>& warnings);
	};
}
