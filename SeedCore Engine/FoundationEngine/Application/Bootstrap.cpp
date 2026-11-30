#include <FoundationEngine/Application/Bootstrap.h>

namespace SeedCore
{
	Bootstrap::Bootstrap()
	{
		Int registers[4] = {};
		__cpuid(registers, 0);
		Bool supported = registers[0] >= 7;
		if (supported)
		{
			__cpuid(registers, 1);
			supported = (registers[2] & (1 << 27)) != 0 && (registers[2] & (1 << 28)) != 0;
		}
		if (supported)
		{
#if defined(__clang__)
			Uint32 low = 0;
			Uint32 high = 0;
			__asm__ volatile("xgetbv" : "=a"(low), "=d"(high) : "c"(0));
			Uint64 enabled = (static_cast<Uint64>(high) << 32) | low;
#else
			Uint64 enabled = _xgetbv(0);
#endif
			supported = (enabled & 0x6) == 0x6;
		}
		if (supported)
		{
			__cpuidex(registers, 7, 0);
			supported = (registers[1] & (1 << 5)) != 0;
		}
		if (!supported)
		{
			MessageBoxW(nullptr, L"この CPU は AVX2 に対応していないため起動できません。", L"SeedCore Engine", MB_OK | MB_ICONERROR);
			ExitProcess(1);
		}

		setlocale(LC_CTYPE, ".UTF8");
	}
}