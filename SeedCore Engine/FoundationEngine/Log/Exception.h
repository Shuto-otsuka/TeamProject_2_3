#pragma once
#include <FoundationEngine/Log/LogSystem.h>

#define SC_THROW(fmt, ...) \
	throw SeedCore::Exception(std::format(fmt, ##__VA_ARGS__), std::source_location::current())

#define SC_LOG_EXCEPTION(record, fmt, ...) \
	SeedCore::LogSystem::Push(record, std::format(fmt, ##__VA_ARGS__))

namespace SeedCore
{
	class Exception : public std::runtime_error
	{
	public:
		Exception(const std::string& message, const std::source_location& loc) : std::runtime_error(std::format("[{}:{}] {}", loc.file_name(), loc.line(), message))
		{
			/// No Code
		}
	};
}