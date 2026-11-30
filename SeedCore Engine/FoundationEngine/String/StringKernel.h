#pragma once

namespace SeedCore
{
	class StringKernel
	{
	public:
		SC_CONSTEX Size Npos = static_cast<Size>(-1);

	public:
		NODISCARD static Uint64 HashView(const Char* data, Size size);

		NODISCARD static Uint64 HashInline(const Byte* storage);

	public:
		NODISCARD static Bool EqualView(const Char* first, const Char* second, Size size);

		NODISCARD static Bool EqualInline(const Byte* first, const Byte* second);

	public:
		NODISCARD static Int CompareView(const Char* first, Size firstSize, const Char* second, Size secondSize);

		NODISCARD static Int CompareInline(const Byte* first, const Byte* second);

	public:
		NODISCARD static Size FindCharacter(const Char* data, Size size, Char character);

		NODISCARD static Size RfindCharacter(const Char* data, Size size, Char character);

	public:
		NODISCARD static Size FindView(const Char* data, Size size, const Char* needle, Size needleSize);

		NODISCARD static Size RfindView(const Char* data, Size size, const Char* needle, Size needleSize);

	public:
		NODISCARD static Size FindAny(const Char* data, Size size, const Char* set, Size setSize);

		NODISCARD static Size RfindAny(const Char* data, Size size, const Char* set, Size setSize);

	public:
		NODISCARD static Size FindOther(const Char* data, Size size, const Char* set, Size setSize);

		NODISCARD static Size RfindOther(const Char* data, Size size, const Char* set, Size setSize);

	public:
		NODISCARD static Bool IsAscii(const Char* data, Size size);

		NODISCARD static Bool IsUtf8(const Char* data, Size size);

	public:
		NODISCARD static Size CountUtf8(const Char* data, Size size);

	public:
		NODISCARD static Size EncodeUtf16(const Char* data, Size size, Char16* output);
		
		NODISCARD static Size EncodeUtf8(const Char16* data, Size size, Char* output);

	private:
		SC_CONSTEX Uint64 prime0_ = 0xa0761d6478bd642full;

		SC_CONSTEX Uint64 prime1_ = 0xe7037ed1a0b428dbull;

		SC_CONSTEX Uint64 prime2_ = 0x8ebc6af09c88c6e3ull;

		SC_CONSTEX Uint64 prime3_ = 0x589965cc75374cc3ull;

		SC_CONSTEX Uint64 prime4_ = 0x1d8e4e27c47d124full;

		static const StaticArray<Uint64, 256> compress_;
	};
}