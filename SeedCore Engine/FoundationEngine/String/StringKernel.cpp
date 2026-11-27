#include <FoundationEngine/String/StringKernel.h>

namespace SeedCore
{
	Uint64 StringKernel::HashView(const Char* data, Size size)
	{
		auto read32 = [](const Char* pointer)
			{
				Uint32 value = 0;
				std::memcpy(&value, pointer, sizeof(Uint32));
				return static_cast<Uint64>(value);
			};

		if (size <= 23)
		{
			auto readPartial = [data, &read32](Size offset, Size count)
				{
					if (count >= 4)
					{
						return read32(data + offset) | (read32(data + offset + count - 4) << ((count - 4) * 8));
					}
					if (count == 0)
					{
						return static_cast<Uint64>(0);
					}
					return static_cast<Uint64>(static_cast<Uint8>(data[offset])) | (static_cast<Uint64>(static_cast<Uint8>(data[offset + (count >> 1)])) << ((count >> 1) * 8)) | (static_cast<Uint64>(static_cast<Uint8>(data[offset + count - 1])) << ((count - 1) * 8));
				};

			Size firstSize = size < 8 ? size : 8;
			Size secondSize = size < 8 ? 0 : (size < 16 ? size - 8 : 8);
			Size thirdSize = size < 16 ? 0 : size - 16;
			Uint64 words[3] = { readPartial(0, firstSize), readPartial(8, secondSize), readPartial(16, thirdSize) | (static_cast<Uint64>(23 - size) << 56) };
			return HashInline(reinterpret_cast<const Byte*>(words));
		}

		auto mix = [](Uint64 first, Uint64 second)
			{
				Uint64 high = 0;
				Uint64 low = _umul128(first, second, &high);
				return low ^ high;
			};
		auto read64 = [](const Char* pointer)
			{
				Uint64 value = 0;
				std::memcpy(&value, pointer, sizeof(Uint64));
				return value;
			};

		const Char* pointer = data;
		Size remaining = size;
		Uint64 seed = mix(static_cast<Uint64>(size) ^ prime0_, prime1_);

		if (remaining > 112)
		{
			Uint64 lanes[7] = { seed, seed, seed, seed, seed, seed, seed };
			constexpr Uint64 primes[7] = { prime0_, prime1_, prime2_, prime3_, prime4_, prime0_ ^ prime2_, prime1_ ^ prime3_ };
			while (remaining > 112)
			{
				for (Size laneIndex = 0;laneIndex < 7;++laneIndex)
				{
					lanes[laneIndex] = mix(read64(pointer + laneIndex * 16) ^ primes[laneIndex], read64(pointer + laneIndex * 16 + 8) ^ lanes[laneIndex]);
				}
				pointer += 112;
				remaining -= 112;
			}
			seed = lanes[0] ^ lanes[1] ^ lanes[2] ^ lanes[3] ^ lanes[4] ^ lanes[5] ^ lanes[6];
		}

		while (remaining > 16)
		{
			seed = mix(read64(pointer) ^ prime2_, read64(pointer + 8) ^ seed);
			pointer += 16;
			remaining -= 16;
		}

		Uint64 mixed = mix(read64(data + size - 16) ^ prime3_, read64(data + size - 8) ^ seed);
		return mix(mixed ^ prime4_, seed ^ prime0_);
	}

	Uint64 StringKernel::HashInline(const Byte* storage)
	{
		auto mix = [](Uint64 first, Uint64 second)
			{
				Uint64 high = 0;
				Uint64 low = _umul128(first, second, &high);
				return low ^ high;
			};
		auto read64 = [](const Byte* pointer)
			{
				Uint64 value = 0;
				std::memcpy(&value, pointer, sizeof(Uint64));
				return value;
			};

		Uint64 first = mix(read64(storage) ^ prime0_, read64(storage + 8) ^ prime1_);
		Uint64 second = mix(read64(storage + 16) ^ prime2_, first ^ prime3_);
		return mix(first ^ prime4_, second ^ prime1_);
	}

	Bool StringKernel::EqualView(const Char* first, const Char* second, Size size)
	{
		auto read32 = [](const Char* pointer)
			{
				Uint32 value = 0;
				std::memcpy(&value, pointer, sizeof(Uint32));
				return value;
			};
		auto read64 = [](const Char* pointer)
			{
				Uint64 value = 0;
				std::memcpy(&value, pointer, sizeof(Uint64));
				return value;
			};

		if (size >= 32)
		{
			Size offset = 0;
			while (offset + 32 < size)
			{
				__m256i firstBlock = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(first + offset));
				__m256i secondBlock = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(second + offset));
				if (static_cast<Uint32>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(firstBlock, secondBlock))) != 0xFFFFFFFFu)
				{
					return false;
				}
				offset += 32;
			}
			__m256i firstTail = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(first + size - 32));
			__m256i secondTail = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(second + size - 32));
			return static_cast<Uint32>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(firstTail, secondTail))) == 0xFFFFFFFFu;
		}
		if (size >= 16)
		{
			__m128i head = _mm_cmpeq_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(first)), _mm_loadu_si128(reinterpret_cast<const __m128i*>(second)));
			__m128i tail = _mm_cmpeq_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(first + size - 16)), _mm_loadu_si128(reinterpret_cast<const __m128i*>(second + size - 16)));
			return _mm_movemask_epi8(_mm_and_si128(head, tail)) == 0xFFFF;
		}
		if (size >= 8)
		{
			return ((read64(first) ^ read64(second)) | (read64(first + size - 8) ^ read64(second + size - 8))) == 0;
		}
		if (size >= 4)
		{
			return ((read32(first) ^ read32(second)) | (read32(first + size - 4) ^ read32(second + size - 4))) == 0;
		}
		if (size == 0)
		{
			return true;
		}
		return first[0] == second[0] && first[size >> 1] == second[size >> 1] && first[size - 1] == second[size - 1];
	}

	Bool StringKernel::EqualInline(const Byte* first, const Byte* second)
	{
		auto read64 = [](const Byte* pointer)
			{
				Uint64 value = 0;
				std::memcpy(&value, pointer, sizeof(Uint64));
				return value;
			};

		return ((read64(first) ^ read64(second)) | (read64(first + 8) ^ read64(second + 8)) | (read64(first + 16) ^ read64(second + 16))) == 0;
	}

	Int StringKernel::CompareView(const Char* first, Size firstSize, const Char* second, Size secondSize)
	{
		auto read32 = [](const Char* pointer)
			{
				Uint32 value = 0;
				std::memcpy(&value, pointer, sizeof(Uint32));
				return _byteswap_ulong(value);
			};
		auto read64 = [](const Char* pointer)
			{
				Uint64 value = 0;
				std::memcpy(&value, pointer, sizeof(Uint64));
				return _byteswap_uint64(value);
			};
		auto differ = [first, second](Size index)
			{
				return static_cast<Uint8>(first[index]) < static_cast<Uint8>(second[index]) ? -1 : 1;
			};

		Size size = firstSize < secondSize ? firstSize : secondSize;
		if (size >= 16)
		{
			Size offset = 0;
			while (offset + 32 <= size)
			{
				__m256i firstBlock = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(first + offset));
				__m256i secondBlock = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(second + offset));
				Uint32 mask = ~static_cast<Uint32>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(firstBlock, secondBlock)));
				if (mask != 0)
				{
					return differ(offset + std::countr_zero(mask));
				}
				offset += 32;
			}
			while (offset < size)
			{
				Size start = offset + 16 <= size ? offset : size - 16;
				__m128i firstBlock = _mm_loadu_si128(reinterpret_cast<const __m128i*>(first + start));
				__m128i secondBlock = _mm_loadu_si128(reinterpret_cast<const __m128i*>(second + start));
				Uint32 mask = ~static_cast<Uint32>(_mm_movemask_epi8(_mm_cmpeq_epi8(firstBlock, secondBlock))) & 0xFFFFu;
				if (mask != 0)
				{
					return differ(start + std::countr_zero(mask));
				}
				offset = start + 16;
			}
		}
		else if (size >= 8)
		{
			Uint64 firstHead = read64(first);
			Uint64 secondHead = read64(second);
			if (firstHead != secondHead)
			{
				return firstHead < secondHead ? -1 : 1;
			}
			Uint64 firstTail = read64(first + size - 8);
			Uint64 secondTail = read64(second + size - 8);
			if (firstTail != secondTail)
			{
				return firstTail < secondTail ? -1 : 1;
			}
		}
		else if (size >= 4)
		{
			Uint32 firstHead = read32(first);
			Uint32 secondHead = read32(second);
			if (firstHead != secondHead)
			{
				return firstHead < secondHead ? -1 : 1;
			}
			Uint32 firstTail = read32(first + size - 4);
			Uint32 secondTail = read32(second + size - 4);
			if (firstTail != secondTail)
			{
				return firstTail < secondTail ? -1 : 1;
			}
		}
		else
		{
			for (Size index = 0;index < size;++index)
			{
				if (first[index] != second[index])
				{
					return differ(index);
				}
			}
		}
		return firstSize < secondSize ? -1 : (firstSize > secondSize ? 1 : 0);
	}

	Int StringKernel::CompareInline(const Byte* first, const Byte* second)
	{
		auto read64 = [](const Byte* pointer)
			{
				Uint64 value = 0;
				std::memcpy(&value, pointer, sizeof(Uint64));
				return _byteswap_uint64(value);
			};

		Uint64 firstWords[3] = { read64(first), read64(first + 8), read64(first + 16) & ~static_cast<Uint64>(0xFF) };
		Uint64 secondWords[3] = { read64(second), read64(second + 8), read64(second + 16) & ~static_cast<Uint64>(0xFF) };
		for (Size wordIndex = 0;wordIndex < 3;++wordIndex)
		{
			if (firstWords[wordIndex] != secondWords[wordIndex])
			{
				return firstWords[wordIndex] < secondWords[wordIndex] ? -1 : 1;
			}
		}
		Uint8 firstTag = static_cast<Uint8>(first[23]);
		Uint8 secondTag = static_cast<Uint8>(second[23]);
		return firstTag > secondTag ? -1 : (firstTag < secondTag ? 1 : 0);
	}

	Size StringKernel::FindCharacter(const Char* data, Size size, Char character)
	{
		auto read64 = [](const Char* pointer)
			{
				Uint64 value = 0;
				std::memcpy(&value, pointer, sizeof(Uint64));
				return value;
			};
		auto read32 = [](const Char* pointer)
			{
				Uint32 value = 0;
				std::memcpy(&value, pointer, sizeof(Uint32));
				return static_cast<Uint64>(value);
			};
		auto matches = [character](Uint64 word)
			{
				Uint64 low = 0x7F7F7F7F7F7F7F7Full;
				Uint64 difference = word ^ (0x0101010101010101ull * static_cast<Uint8>(character));
				return ~(((difference & low) + low) | difference | low);
			};

		if (size >= 32)
		{
			__m256i pattern = _mm256_set1_epi8(character);
			Size offset = 0;
			while (offset + 64 <= size)
			{
				__m256i firstMatch = _mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + offset)), pattern);
				__m256i secondMatch = _mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + offset + 32)), pattern);
				if (!_mm256_testz_si256(_mm256_or_si256(firstMatch, secondMatch), _mm256_or_si256(firstMatch, secondMatch)))
				{
					Uint64 mask = static_cast<Uint64>(static_cast<Uint32>(_mm256_movemask_epi8(firstMatch))) | (static_cast<Uint64>(static_cast<Uint32>(_mm256_movemask_epi8(secondMatch))) << 32);
					return offset + std::countr_zero(mask);
				}
				offset += 64;
			}
			while (offset + 32 <= size)
			{
				Uint32 mask = static_cast<Uint32>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + offset)), pattern)));
				if (mask != 0)
				{
					return offset + std::countr_zero(mask);
				}
				offset += 32;
			}
			if (offset < size)
			{
				Uint32 mask = static_cast<Uint32>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + size - 32)), pattern)));
				mask >>= 32 - (size - offset);
				if (mask != 0)
				{
					return offset + std::countr_zero(mask);
				}
			}
			return Npos;
		}
		if (size >= 16)
		{
			__m128i pattern = _mm_set1_epi8(character);
			Uint32 head = static_cast<Uint32>(_mm_movemask_epi8(_mm_cmpeq_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(data)), pattern)));
			if (head != 0)
			{
				return std::countr_zero(head);
			}
			Uint32 tail = static_cast<Uint32>(_mm_movemask_epi8(_mm_cmpeq_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(data + size - 16)), pattern)));
			if (tail != 0)
			{
				return size - 16 + std::countr_zero(tail);
			}
			return Npos;
		}
		if (size >= 8)
		{
			Uint64 head = matches(read64(data));
			if (head != 0)
			{
				return std::countr_zero(head) / 8;
			}
			Uint64 tail = matches(read64(data + size - 8));
			if (tail != 0)
			{
				return size - 8 + std::countr_zero(tail) / 8;
			}
			return Npos;
		}
		if (size >= 4)
		{
			Uint64 head = matches(read32(data)) & 0x80808080ull;
			if (head != 0)
			{
				return std::countr_zero(head) / 8;
			}
			Uint64 tail = matches(read32(data + size - 4)) & 0x80808080ull;
			if (tail != 0)
			{
				return size - 4 + std::countr_zero(tail) / 8;
			}
			return Npos;
		}
		for (Size index = 0;index < size;++index)
		{
			if (data[index] == character)
			{
				return index;
			}
		}
		return Npos;
	}

	Size StringKernel::RfindCharacter(const Char* data, Size size, Char character)
	{
		auto read64 = [](const Char* pointer)
			{
				Uint64 value = 0;
				std::memcpy(&value, pointer, sizeof(Uint64));
				return value;
			};
		auto read32 = [](const Char* pointer)
			{
				Uint32 value = 0;
				std::memcpy(&value, pointer, sizeof(Uint32));
				return static_cast<Uint64>(value);
			};
		auto matches = [character](Uint64 word)
			{
				Uint64 low = 0x7F7F7F7F7F7F7F7Full;
				Uint64 difference = word ^ (0x0101010101010101ull * static_cast<Uint8>(character));
				return ~(((difference & low) + low) | difference | low);
			};

		if (size >= 32)
		{
			__m256i pattern = _mm256_set1_epi8(character);
			Size end = size;
			while (end >= 32)
			{
				Uint32 mask = static_cast<Uint32>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + end - 32)), pattern)));
				if (mask != 0)
				{
					return end - 32 + 31 - std::countl_zero(mask);
				}
				end -= 32;
			}
			if (end > 0)
			{
				Uint32 mask = static_cast<Uint32>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data)), pattern)));
				mask &= (1u << end) - 1;
				if (mask != 0)
				{
					return 31 - std::countl_zero(mask);
				}
			}
			return Npos;
		}
		if (size >= 16)
		{
			__m128i pattern = _mm_set1_epi8(character);
			Uint32 tail = static_cast<Uint32>(_mm_movemask_epi8(_mm_cmpeq_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(data + size - 16)), pattern)));
			if (tail != 0)
			{
				return size - 16 + 31 - std::countl_zero(tail);
			}
			Uint32 head = static_cast<Uint32>(_mm_movemask_epi8(_mm_cmpeq_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(data)), pattern)));
			if (head != 0)
			{
				return 31 - std::countl_zero(head);
			}
			return Npos;
		}
		if (size >= 8)
		{
			Uint64 tail = matches(read64(data + size - 8));
			if (tail != 0)
			{
				return size - 8 + (63 - std::countl_zero(tail)) / 8;
			}
			Uint64 head = matches(read64(data));
			if (head != 0)
			{
				return (63 - std::countl_zero(head)) / 8;
			}
			return Npos;
		}
		if (size >= 4)
		{
			Uint64 tail = matches(read32(data + size - 4)) & 0x80808080ull;
			if (tail != 0)
			{
				return size - 4 + (63 - std::countl_zero(tail)) / 8;
			}
			Uint64 head = matches(read32(data)) & 0x80808080ull;
			if (head != 0)
			{
				return (63 - std::countl_zero(head)) / 8;
			}
			return Npos;
		}
		for (Size index = size;index > 0;--index)
		{
			if (data[index - 1] == character)
			{
				return index - 1;
			}
		}
		return Npos;
	}

	Size StringKernel::FindView(const Char* data, Size size, const Char* needle, Size needleSize)
	{
		if (needleSize == 0)
		{
			return 0;
		}
		if (needleSize > size)
		{
			return Npos;
		}
		if (needleSize == 1)
		{
			return FindCharacter(data, size, needle[0]);
		}

		Size positionCount = size - needleSize + 1;
		Size lastOffset = needleSize - 1;
		Size middleSize = needleSize - 2;
		auto verify = [data, needle, middleSize](Size position)
			{
				return EqualView(data + position + 1, needle + 1, middleSize);
			};

		Size position = 0;
		if (positionCount >= 32)
		{
			__m256i first = _mm256_set1_epi8(needle[0]);
			__m256i last = _mm256_set1_epi8(needle[lastOffset]);
			auto scan = [&](Size start, Uint32 keep)
				{
					__m256i firstBlock = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + start));
					__m256i lastBlock = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + start + lastOffset));
					Uint32 mask = static_cast<Uint32>(_mm256_movemask_epi8(_mm256_and_si256(_mm256_cmpeq_epi8(firstBlock, first), _mm256_cmpeq_epi8(lastBlock, last)))) & keep;
					while (mask != 0)
					{
						Size candidate = start + std::countr_zero(mask);
						if (verify(candidate))
						{
							return candidate;
						}
						mask &= mask - 1;
					}
					return Npos;
				};
			while (position + 32 <= positionCount)
			{
				Size found = scan(position, 0xFFFFFFFFu);
				if (found != Npos)
				{
					return found;
				}
				position += 32;
			}
			if (position < positionCount)
			{
				Size start = positionCount - 32;
				return scan(start, ~((1u << (position - start)) - 1));
			}
			return Npos;
		}
		if (positionCount >= 16)
		{
			__m128i first = _mm_set1_epi8(needle[0]);
			__m128i last = _mm_set1_epi8(needle[lastOffset]);
			auto scan = [&](Size start, Uint32 keep)
				{
					__m128i firstBlock = _mm_loadu_si128(reinterpret_cast<const __m128i*>(data + start));
					__m128i lastBlock = _mm_loadu_si128(reinterpret_cast<const __m128i*>(data + start + lastOffset));
					Uint32 mask = static_cast<Uint32>(_mm_movemask_epi8(_mm_and_si128(_mm_cmpeq_epi8(firstBlock, first), _mm_cmpeq_epi8(lastBlock, last)))) & keep;
					while (mask != 0)
					{
						Size candidate = start + std::countr_zero(mask);
						if (verify(candidate))
						{
							return candidate;
						}
						mask &= mask - 1;
					}
					return Npos;
				};
			Size found = scan(0, 0xFFFFu);
			if (found != Npos || positionCount == 16)
			{
				return found;
			}
			Size start = positionCount - 16;
			return scan(start, 0xFFFFu & ~((1u << (16 - start)) - 1));
		}
		for (;position < positionCount;++position)
		{
			if (data[position] == needle[0] && data[position + lastOffset] == needle[lastOffset] && verify(position))
			{
				return position;
			}
		}
		return Npos;
	}

	Size StringKernel::RfindView(const Char* data, Size size, const Char* needle, Size needleSize)
	{
		if (needleSize == 0)
		{
			return size;
		}
		if (needleSize > size)
		{
			return Npos;
		}
		if (needleSize == 1)
		{
			return RfindCharacter(data, size, needle[0]);
		}

		Size positionCount = size - needleSize + 1;
		Size lastOffset = needleSize - 1;
		Size middleSize = needleSize - 2;
		auto verify = [data, needle, middleSize](Size position)
			{
				return EqualView(data + position + 1, needle + 1, middleSize);
			};

		if (positionCount >= 32)
		{
			__m256i first = _mm256_set1_epi8(needle[0]);
			__m256i last = _mm256_set1_epi8(needle[lastOffset]);
			auto scan = [&](Size start, Uint32 keep)
				{
					__m256i firstBlock = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + start));
					__m256i lastBlock = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + start + lastOffset));
					Uint32 mask = static_cast<Uint32>(_mm256_movemask_epi8(_mm256_and_si256(_mm256_cmpeq_epi8(firstBlock, first), _mm256_cmpeq_epi8(lastBlock, last)))) & keep;
					while (mask != 0)
					{
						Size bit = 31 - std::countl_zero(mask);
						if (verify(start + bit))
						{
							return start + bit;
						}
						mask &= ~(1u << bit);
					}
					return Npos;
				};
			Size end = positionCount;
			while (end >= 32)
			{
				Size found = scan(end - 32, 0xFFFFFFFFu);
				if (found != Npos)
				{
					return found;
				}
				end -= 32;
			}
			if (end > 0)
			{
				return scan(0, (1u << end) - 1);
			}
			return Npos;
		}
		if (positionCount >= 16)
		{
			__m128i first = _mm_set1_epi8(needle[0]);
			__m128i last = _mm_set1_epi8(needle[lastOffset]);
			auto scan = [&](Size start, Uint32 keep)
				{
					__m128i firstBlock = _mm_loadu_si128(reinterpret_cast<const __m128i*>(data + start));
					__m128i lastBlock = _mm_loadu_si128(reinterpret_cast<const __m128i*>(data + start + lastOffset));
					Uint32 mask = static_cast<Uint32>(_mm_movemask_epi8(_mm_and_si128(_mm_cmpeq_epi8(firstBlock, first), _mm_cmpeq_epi8(lastBlock, last)))) & keep;
					while (mask != 0)
					{
						Size bit = 31 - std::countl_zero(mask);
						if (verify(start + bit))
						{
							return start + bit;
						}
						mask &= ~(1u << bit);
					}
					return Npos;
				};
			Size start = positionCount - 16;
			Size found = scan(start, 0xFFFFu);
			if (found != Npos || start == 0)
			{
				return found;
			}
			return scan(0, (1u << start) - 1);
		}
		for (Size position = positionCount;position > 0;--position)
		{
			if (data[position - 1] == needle[0] && data[position - 1 + lastOffset] == needle[lastOffset] && verify(position - 1))
			{
				return position - 1;
			}
		}
		return Npos;
	}

	Size StringKernel::FindAny(const Char* data, Size size, const Char* set, Size setSize)
	{
		if (setSize == 1)
		{
			return FindCharacter(data, size, set[0]);
		}

		alignas(16) Uint8 lowTable[16] = {};
		alignas(16) Uint8 highTable[16] = {};
		Uint64 bitmap[4] = {};
		Uint32 highCount = 0;
		for (Size setIndex = 0;setIndex < setSize;++setIndex)
		{
			Uint8 byte = static_cast<Uint8>(set[setIndex]);
			bitmap[byte >> 6] |= 1ull << (byte & 63);
			if (highTable[byte >> 4] == 0)
			{
				if (highCount < 8)
				{
					highTable[byte >> 4] = static_cast<Uint8>(1u << highCount);
				}
				++highCount;
			}
			lowTable[byte & 15] |= highTable[byte >> 4];
		}

		Size offset = 0;
		if (size >= 32 && highCount <= 8)
		{
			__m256i lows = _mm256_broadcastsi128_si256(_mm_load_si128(reinterpret_cast<const __m128i*>(lowTable)));
			__m256i highs = _mm256_broadcastsi128_si256(_mm_load_si128(reinterpret_cast<const __m128i*>(highTable)));
			__m256i nibble = _mm256_set1_epi8(0x0F);
			auto inSet = [&](const Char* pointer)
				{
					__m256i block = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(pointer));
					__m256i low = _mm256_shuffle_epi8(lows, _mm256_and_si256(block, nibble));
					__m256i high = _mm256_shuffle_epi8(highs, _mm256_and_si256(_mm256_srli_epi16(block, 4), nibble));
					return ~static_cast<Uint32>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(_mm256_and_si256(low, high), _mm256_setzero_si256())));
				};
			while (offset + 32 <= size)
			{
				Uint32 mask = inSet(data + offset);
				if (mask != 0)
				{
					return offset + std::countr_zero(mask);
				}
				offset += 32;
			}
			if (offset < size)
			{
				Uint32 mask = inSet(data + size - 32) >> (32 - (size - offset));
				if (mask != 0)
				{
					return offset + std::countr_zero(mask);
				}
			}
			return Npos;
		}
		for (;offset < size;++offset)
		{
			Uint8 byte = static_cast<Uint8>(data[offset]);
			if ((bitmap[byte >> 6] >> (byte & 63)) & 1)
			{
				return offset;
			}
		}
		return Npos;
	}

	Size StringKernel::RfindAny(const Char* data, Size size, const Char* set, Size setSize)
	{
		if (setSize == 1)
		{
			return RfindCharacter(data, size, set[0]);
		}

		alignas(16) Uint8 lowTable[16] = {};
		alignas(16) Uint8 highTable[16] = {};
		Uint64 bitmap[4] = {};
		Uint32 highCount = 0;
		for (Size setIndex = 0;setIndex < setSize;++setIndex)
		{
			Uint8 byte = static_cast<Uint8>(set[setIndex]);
			bitmap[byte >> 6] |= 1ull << (byte & 63);
			if (highTable[byte >> 4] == 0)
			{
				if (highCount < 8)
				{
					highTable[byte >> 4] = static_cast<Uint8>(1u << highCount);
				}
				++highCount;
			}
			lowTable[byte & 15] |= highTable[byte >> 4];
		}

		Size end = size;
		if (size >= 32 && highCount <= 8)
		{
			__m256i lows = _mm256_broadcastsi128_si256(_mm_load_si128(reinterpret_cast<const __m128i*>(lowTable)));
			__m256i highs = _mm256_broadcastsi128_si256(_mm_load_si128(reinterpret_cast<const __m128i*>(highTable)));
			__m256i nibble = _mm256_set1_epi8(0x0F);
			auto inSet = [&](const Char* pointer)
				{
					__m256i block = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(pointer));
					__m256i low = _mm256_shuffle_epi8(lows, _mm256_and_si256(block, nibble));
					__m256i high = _mm256_shuffle_epi8(highs, _mm256_and_si256(_mm256_srli_epi16(block, 4), nibble));
					return ~static_cast<Uint32>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(_mm256_and_si256(low, high), _mm256_setzero_si256())));
				};
			while (end >= 32)
			{
				Uint32 mask = inSet(data + end - 32);
				if (mask != 0)
				{
					return end - 32 + 31 - std::countl_zero(mask);
				}
				end -= 32;
			}
			if (end > 0)
			{
				Uint32 mask = inSet(data) & ((1u << end) - 1);
				if (mask != 0)
				{
					return 31 - std::countl_zero(mask);
				}
			}
			return Npos;
		}
		for (;end > 0;--end)
		{
			Uint8 byte = static_cast<Uint8>(data[end - 1]);
			if ((bitmap[byte >> 6] >> (byte & 63)) & 1)
			{
				return end - 1;
			}
		}
		return Npos;
	}

	Size StringKernel::FindOther(const Char* data, Size size, const Char* set, Size setSize)
	{
		alignas(16) Uint8 lowTable[16] = {};
		alignas(16) Uint8 highTable[16] = {};
		Uint64 bitmap[4] = {};
		Uint32 highCount = 0;
		for (Size setIndex = 0;setIndex < setSize;++setIndex)
		{
			Uint8 byte = static_cast<Uint8>(set[setIndex]);
			bitmap[byte >> 6] |= 1ull << (byte & 63);
			if (highTable[byte >> 4] == 0)
			{
				if (highCount < 8)
				{
					highTable[byte >> 4] = static_cast<Uint8>(1u << highCount);
				}
				++highCount;
			}
			lowTable[byte & 15] |= highTable[byte >> 4];
		}

		Size offset = 0;
		if (size >= 32 && highCount <= 8)
		{
			__m256i lows = _mm256_broadcastsi128_si256(_mm_load_si128(reinterpret_cast<const __m128i*>(lowTable)));
			__m256i highs = _mm256_broadcastsi128_si256(_mm_load_si128(reinterpret_cast<const __m128i*>(highTable)));
			__m256i nibble = _mm256_set1_epi8(0x0F);
			auto outSet = [&](const Char* pointer)
				{
					__m256i block = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(pointer));
					__m256i low = _mm256_shuffle_epi8(lows, _mm256_and_si256(block, nibble));
					__m256i high = _mm256_shuffle_epi8(highs, _mm256_and_si256(_mm256_srli_epi16(block, 4), nibble));
					return static_cast<Uint32>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(_mm256_and_si256(low, high), _mm256_setzero_si256())));
				};
			while (offset + 32 <= size)
			{
				Uint32 mask = outSet(data + offset);
				if (mask != 0)
				{
					return offset + std::countr_zero(mask);
				}
				offset += 32;
			}
			if (offset < size)
			{
				Uint32 mask = outSet(data + size - 32) >> (32 - (size - offset));
				if (mask != 0)
				{
					return offset + std::countr_zero(mask);
				}
			}
			return Npos;
		}
		for (;offset < size;++offset)
		{
			Uint8 byte = static_cast<Uint8>(data[offset]);
			if (((bitmap[byte >> 6] >> (byte & 63)) & 1) == 0)
			{
				return offset;
			}
		}
		return Npos;
	}

	Size StringKernel::RfindOther(const Char* data, Size size, const Char* set, Size setSize)
	{
		alignas(16) Uint8 lowTable[16] = {};
		alignas(16) Uint8 highTable[16] = {};
		Uint64 bitmap[4] = {};
		Uint32 highCount = 0;
		for (Size setIndex = 0;setIndex < setSize;++setIndex)
		{
			Uint8 byte = static_cast<Uint8>(set[setIndex]);
			bitmap[byte >> 6] |= 1ull << (byte & 63);
			if (highTable[byte >> 4] == 0)
			{
				if (highCount < 8)
				{
					highTable[byte >> 4] = static_cast<Uint8>(1u << highCount);
				}
				++highCount;
			}
			lowTable[byte & 15] |= highTable[byte >> 4];
		}

		Size end = size;
		if (size >= 32 && highCount <= 8)
		{
			__m256i lows = _mm256_broadcastsi128_si256(_mm_load_si128(reinterpret_cast<const __m128i*>(lowTable)));
			__m256i highs = _mm256_broadcastsi128_si256(_mm_load_si128(reinterpret_cast<const __m128i*>(highTable)));
			__m256i nibble = _mm256_set1_epi8(0x0F);
			auto outSet = [&](const Char* pointer)
				{
					__m256i block = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(pointer));
					__m256i low = _mm256_shuffle_epi8(lows, _mm256_and_si256(block, nibble));
					__m256i high = _mm256_shuffle_epi8(highs, _mm256_and_si256(_mm256_srli_epi16(block, 4), nibble));
					return static_cast<Uint32>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(_mm256_and_si256(low, high), _mm256_setzero_si256())));
				};
			while (end >= 32)
			{
				Uint32 mask = outSet(data + end - 32);
				if (mask != 0)
				{
					return end - 32 + 31 - std::countl_zero(mask);
				}
				end -= 32;
			}
			if (end > 0)
			{
				Uint32 mask = outSet(data) & ((1u << end) - 1);
				if (mask != 0)
				{
					return 31 - std::countl_zero(mask);
				}
			}
			return Npos;
		}
		for (;end > 0;--end)
		{
			Uint8 byte = static_cast<Uint8>(data[end - 1]);
			if (((bitmap[byte >> 6] >> (byte & 63)) & 1) == 0)
			{
				return end - 1;
			}
		}
		return Npos;
	}
}