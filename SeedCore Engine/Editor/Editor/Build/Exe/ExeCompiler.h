#pragma once

namespace SeedCore
{
	class ExeProgress;

	class ExeCompiler
	{
	public:
		NODISCARD Bool Compile(ExeProgress& progress, std::string& log);

	private:
		DynamicArray<std::string> projects_ =
		{
			"FoundationEngine.Cplusplus.vcxproj",
			"AIEngine.Cplusplus.vcxproj",
			"PhysicsEngine.Cplusplus.vcxproj",
			"AudioEngine.Cplusplus.vcxproj",
			"GraphicsEngine.Cplusplus.vcxproj",
			"SeedCore.Cplusplus.vcxproj",
			"UserProject.Cplusplus.vcxproj",
			"Runtime.vcxproj",
		};
	};
}
