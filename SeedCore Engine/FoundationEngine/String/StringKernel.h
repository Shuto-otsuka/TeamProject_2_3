#pragma once

namespace SeedCore
{
	class StringKernel
	{
	public:
		SC_CONSTEX Size Npos = static_cast<Size>(-1);

	public:
		static Uint64 HashView(const Char* data, Size size);

		static Uint64 HashInline(const Byte* storage);

	public:
		static Bool EqualView(const Char* first, const Char* second, Size size);

		static Bool EqualInline(const Byte* first, const Byte* second);

	public:
		static Int CompareView(const Char* first, Size firstSize, const Char* second, Size secondSize);

		static Int CompareInline(const Byte* first, const Byte* second);

	public:
		static Size FindCharacter(const Char* data, Size size, Char character);

		static Size RfindCharacter(const Char* data, Size size, Char character);

	public:
		static Size FindView(const Char* data, Size size, const Char* needle, Size needleSize);

		static Size RfindView(const Char* data, Size size, const Char* needle, Size needleSize);

	public:
		static Size FindAny(const Char* data, Size size, const Char* set, Size setSize);

		static Size RfindAny(const Char* data, Size size, const Char* set, Size setSize);

	public:
		static Size FindOther(const Char* data, Size size, const Char* set, Size setSize);

		static Size RfindOther(const Char* data, Size size, const Char* set, Size setSize);

	private:
		SC_CONSTEX Uint64 prime0_ = 0xa0761d6478bd642full;

		SC_CONSTEX Uint64 prime1_ = 0xe7037ed1a0b428dbull;

		SC_CONSTEX Uint64 prime2_ = 0x8ebc6af09c88c6e3ull;

		SC_CONSTEX Uint64 prime3_ = 0x589965cc75374cc3ull;

		SC_CONSTEX Uint64 prime4_ = 0x1d8e4e27c47d124full;
	};
}