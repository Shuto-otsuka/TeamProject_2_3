#include <Editor/Editor/Build/Exe/ExeCompiler.h>
#include <Editor/Editor/Build/BuildProcess.h>
#include <Editor/Editor/Build/Exe/ExeProgress.h>
#include <FoundationEngine/File/FileLocator.h>

namespace SeedCore
{
	Bool ExeCompiler::Compile(ExeProgress& progress, std::string& log)
	{
		std::filesystem::path projectRoot = FileLocator::EngineRoot();
		std::filesystem::path vswherePath = projectRoot / "Tools" / "Build" / "vswhere.exe";
		std::wstring findCommand = L"\"" + vswherePath.wstring() + L"\" -latest -products * -requires Microsoft.Component.MSBuild -find MSBuild\\**\\Bin\\MSBuild.exe";

		std::string msbuildPath;
		Bool found = BuildProcess::Run(findCommand, [&msbuildPath](std::string_view line)
			{
				if (msbuildPath.empty() && !line.empty())
				{
					msbuildPath = line;
				}
			});
		if (!found || msbuildPath.empty())
		{
			log = "MSBuild が見つかりませんでした";
			return false;
		}

		std::wstring solutionDirectory = (projectRoot / L"Runtime\\").wstring();
		if (!solutionDirectory.empty() && solutionDirectory.back() == L'\\')
		{
			solutionDirectory.push_back(L'\\');
		}

		std::filesystem::path runtimeProject = projectRoot / "Runtime" / "Runtime.vcxproj";
		std::wstring commandLine = L"\"" + std::filesystem::path(msbuildPath).wstring() + L"\" \"" + runtimeProject.wstring() + L"\" -t:Build -p:Configuration=Release -p:Platform=x64 -m \"-p:SolutionDir=" + solutionDirectory + L"\"";

		DynamicArray<Bool> completed(projects_.size(), false);
		Size completedCount = 0;
		progress.Status(std::format("プロジェクト 0 / {}", projects_.size()));

		auto onLine = [this, &progress, &log, &completed, &completedCount](std::string_view line)
			{
				log += line;
				log += '\n';

				for (Size index = 0;index < projects_.size();++index)
				{
					if (!completed[index] && line.contains(projects_[index] + " -> "))
					{
						completed[index] = true;
						++completedCount;
						progress.Progress(static_cast<Float>(completedCount) / static_cast<Float>(projects_.size()));
						progress.Status(std::format("プロジェクト {} / {}", completedCount, projects_.size()));
					}
				}

				Size compileFlagPosition = line.rfind("/utf-8");
				Size outputPosition = line.find("/OUT:\"");
				if (line.contains("clang-cl.exe") && compileFlagPosition != std::string_view::npos)
				{
					std::string_view sourceFiles = line.substr(compileFlagPosition + 6);
					Size sourceBegin = sourceFiles.find_first_not_of(" \"");
					if (sourceBegin == std::string_view::npos)
					{
						return;
					}
					Size sourceEnd = sourceFiles.find_last_not_of(" \"");
					std::string_view sourceFile = sourceFiles.substr(sourceBegin, sourceEnd - sourceBegin + 1);

					std::string_view projectName;
					Size intermediatePosition = line.find("\\Intermediate\\");
					if (intermediatePosition != std::string_view::npos)
					{
						Size nameBegin = intermediatePosition + 14;
						Size nameEnd = line.find('\\', nameBegin);
						projectName = line.substr(nameBegin, nameEnd - nameBegin);
					}

					progress.Detail(projectName.empty() ? std::format("コンパイル中: {}", sourceFile) : std::format("コンパイル中: {} ({})", sourceFile, projectName));
				}
				else if (outputPosition != std::string_view::npos && (line.contains("lld-link.exe") || line.contains("llvm-lib.exe")))
				{
					Size pathBegin = outputPosition + 6;
					Size pathEnd = line.find('"', pathBegin);
					std::string_view outputPath = line.substr(pathBegin, pathEnd - pathBegin);
					Size fileNameBegin = outputPath.find_last_of("\\/");
					std::string_view outputFile = fileNameBegin == std::string_view::npos ? outputPath : outputPath.substr(fileNameBegin + 1);

					progress.Detail(std::format("リンク中: {}", outputFile));
				}
			};

		return BuildProcess::Run(commandLine, onLine);
	}
}
