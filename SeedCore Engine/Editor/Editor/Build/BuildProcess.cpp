#include <Editor/Editor/Build/BuildProcess.h>

namespace SeedCore
{
	Bool BuildProcess::Run(const std::wstring& commandLine, const std::function<void(std::string_view line)>& onLine)
	{
		SECURITY_ATTRIBUTES securityAttributes{};
		securityAttributes.nLength = sizeof(SECURITY_ATTRIBUTES);
		securityAttributes.bInheritHandle = TRUE;

		HANDLE readHandle = nullptr;
		HANDLE writeHandle = nullptr;
		if (!CreatePipe(&readHandle, &writeHandle, &securityAttributes, 0))
		{
			return false;
		}
		SetHandleInformation(readHandle, HANDLE_FLAG_INHERIT, 0);

		STARTUPINFOW startupInfo{};
		startupInfo.cb = sizeof(STARTUPINFOW);
		startupInfo.hStdOutput = writeHandle;
		startupInfo.hStdError = writeHandle;
		startupInfo.dwFlags |= STARTF_USESTDHANDLES;

		PROCESS_INFORMATION processInfo{};

		std::wstring mutableCommandLine = commandLine;
		Bool created = CreateProcessW(nullptr, mutableCommandLine.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &startupInfo, &processInfo);

		CloseHandle(writeHandle);

		if (!created)
		{
			CloseHandle(readHandle);
			return false;
		}

		std::string pending;
		auto flush = [&pending, &onLine](Bool all)
			{
				Size begin = 0;
				for (Size end = pending.find('\n');end != std::string::npos;end = pending.find('\n', begin))
				{
					std::string_view line(pending.data() + begin, end - begin);
					if (!line.empty() && line.back() == '\r')
					{
						line.remove_suffix(1);
					}
					onLine(line);
					begin = end + 1;
				}

				if (all && begin < pending.size())
				{
					std::string_view line(pending.data() + begin, pending.size() - begin);
					if (!line.empty() && line.back() == '\r')
					{
						line.remove_suffix(1);
					}
					onLine(line);
					begin = pending.size();
				}

				pending.erase(0, begin);
			};

		constexpr DWORD overallTimeoutMs = 10 * 60 * 1000;
		constexpr DWORD drainGraceMs = 2000;

		auto startTime = std::chrono::steady_clock::now();
		Bool processExited = false;
		auto processExitTime = startTime;

		Char buffer[4096];
		for (;;)
		{
			DWORD available = 0;
			if (!PeekNamedPipe(readHandle, nullptr, 0, nullptr, &available, nullptr))
			{
				break;
			}

			if (available > 0)
			{
				DWORD bytesRead = 0;
				if (ReadFile(readHandle, buffer, sizeof(buffer), &bytesRead, nullptr) && bytesRead > 0)
				{
					pending.append(buffer, bytesRead);
					flush(false);
				}
				continue;
			}

			if (!processExited && WaitForSingleObject(processInfo.hProcess, 50) == WAIT_OBJECT_0)
			{
				processExited = true;
				processExitTime = std::chrono::steady_clock::now();
			}

			auto now = std::chrono::steady_clock::now();

			if (processExited && std::chrono::duration_cast<std::chrono::milliseconds>(now - processExitTime).count() > drainGraceMs)
			{
				break;
			}

			if (std::chrono::duration_cast<std::chrono::milliseconds>(now - startTime).count() > overallTimeoutMs)
			{
				TerminateProcess(processInfo.hProcess, 1);
				break;
			}
		}

		flush(true);

		WaitForSingleObject(processInfo.hProcess, 1000);

		DWORD exitCode = 1;
		GetExitCodeProcess(processInfo.hProcess, &exitCode);
		if (exitCode == STILL_ACTIVE)
		{
			TerminateProcess(processInfo.hProcess, 1);
			exitCode = 1;
		}

		CloseHandle(readHandle);
		CloseHandle(processInfo.hProcess);
		CloseHandle(processInfo.hThread);

		return exitCode == 0;
	}
}
