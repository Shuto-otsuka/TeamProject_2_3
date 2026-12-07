#include <Editor/Editor/Build/Exe/ExePackager.h>
#include <Editor/Editor/Build/BuildProcess.h>
#include <Editor/Editor/Build/Exe/ExeProgress.h>
#include <FoundationEngine/File/FileLocator.h>

namespace SeedCore
{
	Bool ExePackager::Package(ExeProgress& progress, std::string& log, DynamicArray<std::string>& warnings)
	{
		std::time_t now = std::time(nullptr);
		std::tm localTime{};
		localtime_s(&localTime, &now);
		Char timestamp[32];
		std::strftime(timestamp, sizeof(timestamp), "%Y%m%d_%H%M%S", &localTime);
		std::filesystem::path projectRoot = FileLocator::EngineRoot();
		std::filesystem::path outputDirectory = projectRoot / "Package" / (std::string("Build_") + timestamp);

		std::filesystem::path pythonExecutable = projectRoot / "Platform" / "Python" / "python.exe";
		std::filesystem::path packagerScript = projectRoot / "Tools" / "Python" / "RuntimePackager.py";
		std::wstring commandLine = L"\"" + pythonExecutable.wstring() + L"\" \"" + packagerScript.wstring() + L"\" \"" + projectRoot.wstring() + L"\" \"" + outputDirectory.wstring() + L"\"";

		Uint32 stepIndex = 0;
		Uint32 stepCount = 1;
		std::string stepName;
		std::string warning;

		auto onLine = [&progress, &log, &warnings, &stepIndex, &stepCount, &stepName, &warning](std::string_view line)
			{
				if (line.starts_with("@@progress "))
				{
					std::string_view arguments = line.substr(11);
					const Char* argumentsEnd = arguments.data() + arguments.size();
					Uint32 index = 0;
					Uint32 count = 0;
					std::from_chars_result indexResult = std::from_chars(arguments.data(), argumentsEnd, index);
					if (indexResult.ec != std::errc() || indexResult.ptr == argumentsEnd)
					{
						return;
					}
					std::from_chars_result countResult = std::from_chars(indexResult.ptr + 1, argumentsEnd, count);
					if (countResult.ec != std::errc() || count == 0 || index == 0)
					{
						return;
					}

					stepIndex = index;
					stepCount = count;
					stepName = countResult.ptr == argumentsEnd ? std::string() : std::string(countResult.ptr + 1, argumentsEnd);
					progress.Progress(static_cast<Float>(stepIndex - 1) / static_cast<Float>(stepCount));
					progress.Status(stepName);
					progress.Detail(std::string());
					return;
				}

				if (line.starts_with("@@detail "))
				{
					if (stepIndex == 0)
					{
						return;
					}

					std::string_view arguments = line.substr(9);
					const Char* argumentsEnd = arguments.data() + arguments.size();
					Uint32 done = 0;
					Uint32 total = 0;
					std::from_chars_result doneResult = std::from_chars(arguments.data(), argumentsEnd, done);
					if (doneResult.ec != std::errc() || doneResult.ptr == argumentsEnd)
					{
						return;
					}
					std::from_chars_result totalResult = std::from_chars(doneResult.ptr + 1, argumentsEnd, total);
					if (totalResult.ec != std::errc() || total == 0)
					{
						return;
					}

					progress.Progress((static_cast<Float>(stepIndex - 1) + static_cast<Float>(done) / static_cast<Float>(total)) / static_cast<Float>(stepCount));
					progress.Status(std::format("{}  {} / {}", stepName, done, total));
					progress.Detail(totalResult.ptr == argumentsEnd ? std::string() : std::string(totalResult.ptr + 1, argumentsEnd));
					return;
				}

				if (line.starts_with("@@"))
				{
					return;
				}

				log += line;
				log += '\n';

				if (!warning.empty() && line.starts_with("  "))
				{
					warning += '\n';
					warning += line;
					return;
				}

				if (!warning.empty())
				{
					warnings.push_back(std::move(warning));
					warning.clear();
				}

				if (line.starts_with("警告:") || line.starts_with("[ERROR]"))
				{
					warning = line;
				}
			};

		Bool success = BuildProcess::Run(commandLine, onLine);

		if (!warning.empty())
		{
			warnings.push_back(std::move(warning));
		}

		return success;
	}
}
