#pragma once

namespace SeedCore
{
	enum class StringTag :Uint8
	{
		Static = 0x80,

		Heap = 0xC0,
	};

	enum class StringFlag :Uint32
	{
		None = 0,

		Unshareable = 1,
	};

	struct StringHeader
	{
		std::atomic<Uint32> count_ = 1;

		StringFlag flags_ = StringFlag::None;
	};

	struct StringPointer
	{
		const Byte* data_ = nullptr;

		Uint32 size_ = 0;

		Uint32 hash_ = 0;

		Uint64 capacity_ = 0;
	};

	template<typename T>
	struct StringInline
	{
		SC_CONSTEX Size capacity_ = sizeof(T) == 1 ? 23 : 22 / sizeof(T) - 1;
	};

	SC_STATIC_ASSERT(sizeof(StringHeader) == 8, "StringHeader は 8 バイトでなければなりません");

	SC_STATIC_ASSERT(sizeof(StringPointer) == 24 && alignof(StringPointer) == 8, "StringPointer は 24 バイト、8 バイト境界でなければなりません");
}