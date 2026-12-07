#pragma once

namespace SeedCore
{
	class BuildProcess
	{
	public:
		NODISCARD static Bool Run(const std::wstring& commandLine, const std::function<void(std::string_view line)>& onLine);
	};
}
