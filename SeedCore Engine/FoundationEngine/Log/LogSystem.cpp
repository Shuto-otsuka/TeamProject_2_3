#include <FoundationEngine/Log/LogSystem.h>

namespace SeedCore
{
	DynamicArray<LogEntry> LogSystem::committedLogs_;

	DynamicArray<LogEntry> LogSystem::pendingLogs_;

	std::mutex LogSystem::mutex_;

	void LogSystem::Push(LogLevel level, const std::string& message, const Char* file, Int line)
	{
		LogEntry entry = { level, String(message), String(std::filesystem::path(file).filename().string()), line };

		std::lock_guard<std::mutex> lock(mutex_);
		pendingLogs_.push_back(std::move(entry));
	}

	void LogSystem::Push(const EXCEPTION_RECORD& record, const std::string& message)
	{
		const Char* kind = "例外";
		Uint64 target = 0;
		if (record.ExceptionCode == EXCEPTION_ACCESS_VIOLATION && record.NumberParameters >= 2)
		{
			kind = record.ExceptionInformation[0] == 1 ? "書き込み違反" : "読み込み違反";
			target = static_cast<Uint64>(record.ExceptionInformation[1]);
		}
		else if (record.ExceptionCode == 0xE06D7363)
		{
			kind = "C++例外";
		}

		HMODULE module = nullptr;
		StaticArray<Char, MAX_PATH> path = {};
		Uint64 offset = reinterpret_cast<Uint64>(record.ExceptionAddress);
		if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, static_cast<LPCSTR>(record.ExceptionAddress), &module))
		{
			GetModuleFileNameA(module, path.data(), static_cast<DWORD>(path.size()));
			offset -= reinterpret_cast<Uint64>(module);
		}

		Push(LogLevel::Exception, std::format("{}  {} 0x{:08X}（アドレス 0x{:X}）", message, kind, static_cast<Uint32>(record.ExceptionCode), target), path.data(), static_cast<Int>(offset));
	}

	const DynamicArray<LogEntry>& LogSystem::GetLogs()
	{
		std::lock_guard<std::mutex> lock(mutex_);
		for (LogEntry& entry : pendingLogs_)
		{
			committedLogs_.push_back(std::move(entry));
		}
		pendingLogs_.clear();
		return committedLogs_;
	}

	void LogSystem::Clear()
	{
		std::lock_guard<std::mutex> lock(mutex_);
		pendingLogs_.clear();
		committedLogs_.clear();
	}
}
