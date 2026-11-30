#include <FoundationEngine/String/StringView.h>
#include <FoundationEngine/String/StringKernel.h>
#include <FoundationEngine/Log/Error.h>

namespace SeedCore
{
	template<typename T>
	const T& BasicStringView<T>::at(Size index)const
	{
		if (index >= size_)
		{
			SC_LOG_ERROR("StringView の範囲外を読もうとしました（index {} / size {}）", index, size_);
#if SC_DEBUG
			throw std::out_of_range("BasicStringView::at");
#else
			return zero_;
#endif
		}
		return data_[index];
	}

	template<typename T>
	BasicStringView<T> BasicStringView<T>::substr(Size position, Size count)const
	{
		if (position > size_)
		{
			SC_LOG_ERROR("StringView::substr の位置が範囲外です（position {} / size {}）", position, size_);
#if SC_DEBUG
			throw std::out_of_range("BasicStringView::substr");
#else
			position = size_;
#endif
		}
		return BasicStringView(data_ + position, count < size_ - position ? count : size_ - position);
	}

	template<typename T>
	Size BasicStringView<T>::copy(T* destination, Size count, Size position)const
	{
		if (position > size_)
		{
			SC_LOG_ERROR("StringView::copy の位置が範囲外です（position {} / size {}）", position, size_);
#if SC_DEBUG
			throw std::out_of_range("BasicStringView::copy");
#else
			position = size_;
#endif
		}
		Size copied = count < size_ - position ? count : size_ - position;
		traits_type::copy(destination, data_ + position, copied);
		return copied;
	}

	template<typename T>
	Int BasicStringView<T>::compare(BasicStringView other)const noexcept
	{
		if constexpr (sizeof(T) == 1)
		{
			return StringKernel::CompareView(reinterpret_cast<const Char*>(data_), size_, reinterpret_cast<const Char*>(other.data_), other.size_);
		}
		else
		{
			Size size = size_ < other.size_ ? size_ : other.size_;
			Int result = traits_type::compare(data_, other.data_, size);
			if (result != 0)
			{
				return result < 0 ? -1 : 1;
			}
			return size_ < other.size_ ? -1 : (size_ > other.size_ ? 1 : 0);
		}
	}

	template<typename T>
	Int BasicStringView<T>::compare(Size position, Size count, BasicStringView other)const
	{
		return substr(position, count).compare(other);
	}

	template<typename T>
	Int BasicStringView<T>::compare(Size position, Size count, BasicStringView other, Size otherPosition, Size otherCount)const
	{
		return substr(position, count).compare(other.substr(otherPosition, otherCount));
	}

	template<typename T>
	Int BasicStringView<T>::compare(const T* other)const
	{
		return compare(BasicStringView(other));
	}

	template<typename T>
	Int BasicStringView<T>::compare(Size position, Size count, const T* other)const
	{
		return substr(position, count).compare(BasicStringView(other));
	}

	template<typename T>
	Int BasicStringView<T>::compare(Size position, Size count, const T* other, Size otherCount)const
	{
		return substr(position, count).compare(BasicStringView(other, otherCount));
	}

	template<typename T>
	Bool BasicStringView<T>::starts_with(BasicStringView other)const noexcept
	{
		if (other.size_ > size_)
		{
			return false;
		}
		if constexpr (sizeof(T) == 1)
		{
			return StringKernel::EqualView(reinterpret_cast<const Char*>(data_), reinterpret_cast<const Char*>(other.data_), other.size_);
		}
		else
		{
			return traits_type::compare(data_, other.data_, other.size_) == 0;
		}
	}

	template<typename T>
	Bool BasicStringView<T>::starts_with(T character)const noexcept
	{
		return size_ != 0 && traits_type::eq(data_[0], character);
	}

	template<typename T>
	Bool BasicStringView<T>::starts_with(const T* other)const
	{
		return starts_with(BasicStringView(other));
	}

	template<typename T>
	Bool BasicStringView<T>::ends_with(BasicStringView other)const noexcept
	{
		if (other.size_ > size_)
		{
			return false;
		}
		if constexpr (sizeof(T) == 1)
		{
			return StringKernel::EqualView(reinterpret_cast<const Char*>(data_ + size_ - other.size_), reinterpret_cast<const Char*>(other.data_), other.size_);
		}
		else
		{
			return traits_type::compare(data_ + size_ - other.size_, other.data_, other.size_) == 0;
		}
	}

	template<typename T>
	Bool BasicStringView<T>::ends_with(T character)const noexcept
	{
		return size_ != 0 && traits_type::eq(data_[size_ - 1], character);
	}

	template<typename T>
	Bool BasicStringView<T>::ends_with(const T* other)const
	{
		return ends_with(BasicStringView(other));
	}

	template<typename T>
	Bool BasicStringView<T>::contains(BasicStringView other)const noexcept
	{
		if constexpr (sizeof(T) == 1)
		{
			return StringKernel::FindView(reinterpret_cast<const Char*>(data_), size_, reinterpret_cast<const Char*>(other.data_), other.size_) != StringKernel::Npos;
		}
		else
		{
			return std::basic_string_view<T>(data_, size_).find(std::basic_string_view<T>(other.data_, other.size_)) != npos;
		}
	}

	template<typename T>
	Bool BasicStringView<T>::contains(T character)const noexcept
	{
		if constexpr (sizeof(T) == 1)
		{
			return StringKernel::FindCharacter(reinterpret_cast<const Char*>(data_), size_, static_cast<Char>(character)) != StringKernel::Npos;
		}
		else
		{
			return traits_type::find(data_, size_, character) != nullptr;
		}
	}

	template<typename T>
	Bool BasicStringView<T>::contains(const T* other)const
	{
		return contains(BasicStringView(other));
	}

	template<typename T>
	Size BasicStringView<T>::find(BasicStringView other, Size position)const noexcept
	{
		if constexpr (sizeof(T) == 1)
		{
			if (position > size_)
			{
				return npos;
			}
			Size found = StringKernel::FindView(reinterpret_cast<const Char*>(data_ + position), size_ - position, reinterpret_cast<const Char*>(other.data_), other.size_);
			return found == npos ? npos : found + position;
		}
		else
		{
			return std::basic_string_view<T>(data_, size_).find(std::basic_string_view<T>(other.data_, other.size_), position);
		}
	}

	template<typename T>
	Size BasicStringView<T>::find(T character, Size position)const noexcept
	{
		if constexpr (sizeof(T) == 1)
		{
			if (position >= size_)
			{
				return npos;
			}
			Size found = StringKernel::FindCharacter(reinterpret_cast<const Char*>(data_ + position), size_ - position, static_cast<Char>(character));
			return found == npos ? npos : found + position;
		}
		else
		{
			return std::basic_string_view<T>(data_, size_).find(character, position);
		}
	}

	template<typename T>
	Size BasicStringView<T>::find(const T* other, Size position, Size count)const
	{
		return find(BasicStringView(other, count), position);
	}

	template<typename T>
	Size BasicStringView<T>::find(const T* other, Size position)const
	{
		return find(BasicStringView(other), position);
	}

	template<typename T>
	Size BasicStringView<T>::rfind(BasicStringView other, Size position)const noexcept
	{
		if constexpr (sizeof(T) == 1)
		{
			if (other.size_ > size_)
			{
				return npos;
			}
			Size last = size_ - other.size_;
			Size length = (position < last ? position : last) + other.size_;
			return StringKernel::RfindView(reinterpret_cast<const Char*>(data_), length, reinterpret_cast<const Char*>(other.data_), other.size_);
		}
		else
		{
			return std::basic_string_view<T>(data_, size_).rfind(std::basic_string_view<T>(other.data_, other.size_), position);
		}
	}

	template<typename T>
	Size BasicStringView<T>::rfind(T character, Size position)const noexcept
	{
		if constexpr (sizeof(T) == 1)
		{
			Size length = position < size_ ? position + 1 : size_;
			return StringKernel::RfindCharacter(reinterpret_cast<const Char*>(data_), length, static_cast<Char>(character));
		}
		else
		{
			return std::basic_string_view<T>(data_, size_).rfind(character, position);
		}
	}

	template<typename T>
	Size BasicStringView<T>::rfind(const T* other, Size position, Size count)const
	{
		return rfind(BasicStringView(other, count), position);
	}

	template<typename T>
	Size BasicStringView<T>::rfind(const T* other, Size position)const
	{
		return rfind(BasicStringView(other), position);
	}

	template<typename T>
	Size BasicStringView<T>::find_first_of(BasicStringView other, Size position)const noexcept
	{
		if constexpr (sizeof(T) == 1)
		{
			if (position >= size_)
			{
				return npos;
			}
			Size found = StringKernel::FindAny(reinterpret_cast<const Char*>(data_ + position), size_ - position, reinterpret_cast<const Char*>(other.data_), other.size_);
			return found == npos ? npos : found + position;
		}
		else
		{
			return std::basic_string_view<T>(data_, size_).find_first_of(std::basic_string_view<T>(other.data_, other.size_), position);
		}
	}

	template<typename T>
	Size BasicStringView<T>::find_first_of(T character, Size position)const noexcept
	{
		return find(character, position);
	}

	template<typename T>
	Size BasicStringView<T>::find_first_of(const T* other, Size position, Size count)const
	{
		return find_first_of(BasicStringView(other, count), position);
	}

	template<typename T>
	Size BasicStringView<T>::find_first_of(const T* other, Size position)const
	{
		return find_first_of(BasicStringView(other), position);
	}

	template<typename T>
	Size BasicStringView<T>::find_last_of(BasicStringView other, Size position)const noexcept
	{
		if constexpr (sizeof(T) == 1)
		{
			Size length = position < size_ ? position + 1 : size_;
			return StringKernel::RfindAny(reinterpret_cast<const Char*>(data_), length, reinterpret_cast<const Char*>(other.data_), other.size_);
		}
		else
		{
			return std::basic_string_view<T>(data_, size_).find_last_of(std::basic_string_view<T>(other.data_, other.size_), position);
		}
	}

	template<typename T>
	Size BasicStringView<T>::find_last_of(T character, Size position)const noexcept
	{
		return rfind(character, position);
	}

	template<typename T>
	Size BasicStringView<T>::find_last_of(const T* other, Size position, Size count)const
	{
		return find_last_of(BasicStringView(other, count), position);
	}

	template<typename T>
	Size BasicStringView<T>::find_last_of(const T* other, Size position)const
	{
		return find_last_of(BasicStringView(other), position);
	}

	template<typename T>
	Size BasicStringView<T>::find_first_not_of(BasicStringView other, Size position)const noexcept
	{
		if constexpr (sizeof(T) == 1)
		{
			if (position >= size_)
			{
				return npos;
			}
			Size found = StringKernel::FindOther(reinterpret_cast<const Char*>(data_ + position), size_ - position, reinterpret_cast<const Char*>(other.data_), other.size_);
			return found == npos ? npos : found + position;
		}
		else
		{
			return std::basic_string_view<T>(data_, size_).find_first_not_of(std::basic_string_view<T>(other.data_, other.size_), position);
		}
	}

	template<typename T>
	Size BasicStringView<T>::find_first_not_of(T character, Size position)const noexcept
	{
		return find_first_not_of(BasicStringView(&character, 1), position);
	}

	template<typename T>
	Size BasicStringView<T>::find_first_not_of(const T* other, Size position, Size count)const
	{
		return find_first_not_of(BasicStringView(other, count), position);
	}

	template<typename T>
	Size BasicStringView<T>::find_first_not_of(const T* other, Size position)const
	{
		return find_first_not_of(BasicStringView(other), position);
	}

	template<typename T>
	Size BasicStringView<T>::find_last_not_of(BasicStringView other, Size position)const noexcept
	{
		if constexpr (sizeof(T) == 1)
		{
			Size length = position < size_ ? position + 1 : size_;
			return StringKernel::RfindOther(reinterpret_cast<const Char*>(data_), length, reinterpret_cast<const Char*>(other.data_), other.size_);
		}
		else
		{
			return std::basic_string_view<T>(data_, size_).find_last_not_of(std::basic_string_view<T>(other.data_, other.size_), position);
		}
	}

	template<typename T>
	Size BasicStringView<T>::find_last_not_of(T character, Size position)const noexcept
	{
		return find_last_not_of(BasicStringView(&character, 1), position);
	}

	template<typename T>
	Size BasicStringView<T>::find_last_not_of(const T* other, Size position, Size count)const
	{
		return find_last_not_of(BasicStringView(other, count), position);
	}

	template<typename T>
	Size BasicStringView<T>::find_last_not_of(const T* other, Size position)const
	{
		return find_last_not_of(BasicStringView(other), position);
	}

	template<typename T>
	Uint32 BasicStringView<T>::hash()const noexcept
	{
		Uint32 hash = static_cast<Uint32>(StringKernel::HashView(reinterpret_cast<const Char*>(data_), size_ * sizeof(T)) >> 32);
		return hash == 0 ? 1 : hash;
	}

	template<typename T>
	Bool BasicStringView<T>::is_ascii()const noexcept
	{
		if constexpr (sizeof(T) == 1)
		{
			return StringKernel::IsAscii(reinterpret_cast<const Char*>(data_), size_);
		}
		else
		{
			Uint32 combined = 0;
			for (Size index = 0;index < size_;++index)
			{
				combined |= static_cast<Uint32>(data_[index]);
			}
			return combined < 0x80;
		}
	}

	template<typename T>
	Bool BasicStringView<T>::is_utf8()const noexcept requires(sizeof(T) == 1)
	{
		return StringKernel::IsUtf8(reinterpret_cast<const Char*>(data_), size_);
	}

	template<typename T>
	Size BasicStringView<T>::count()const noexcept
	{
		if constexpr (sizeof(T) == 1)
		{
			return StringKernel::CountUtf8(reinterpret_cast<const Char*>(data_), size_);
		}
		else if constexpr (sizeof(T) == 2)
		{
			Size lows = 0;
			for (Size index = 0;index < size_;++index)
			{
				lows += (static_cast<Uint32>(data_[index]) & 0xFC00) == 0xDC00;
			}
			return size_ - lows;
		}
		else
		{
			return size_;
		}
	}

	template<typename T>
	Bool BasicStringView<T>::equal_fold(BasicStringView other)const noexcept
	{
		auto fold = [](T character)
			{
				Uint32 value = static_cast<Uint32>(static_cast<std::make_unsigned_t<T>>(character));
				return value - 'A' < 26 ? value + ('a' - 'A') : value;
			};

		if (size_ != other.size_)
		{
			return false;
		}
		for (Size index = 0;index < size_;++index)
		{
			if (fold(data_[index]) != fold(other.data_[index]))
			{
				return false;
			}
		}
		return true;
	}

	template<typename T>
	Int BasicStringView<T>::compare_fold(BasicStringView other)const noexcept
	{
		auto fold = [](T character)
			{
				Uint32 value = static_cast<Uint32>(static_cast<std::make_unsigned_t<T>>(character));
				return value - 'A' < 26 ? value + ('a' - 'A') : value;
			};

		Size size = size_ < other.size_ ? size_ : other.size_;
		for (Size index = 0;index < size;++index)
		{
			Uint32 first = fold(data_[index]);
			Uint32 second = fold(other.data_[index]);
			if (first != second)
			{
				return first < second ? -1 : 1;
			}
		}
		return size_ < other.size_ ? -1 : (size_ > other.size_ ? 1 : 0);
	}

	template<typename T>
	BasicStringView<T> BasicStringView<T>::trim()const noexcept
	{
		const T spaces[] = { T(' '), T('\t'), T('\r'), T('\n'), T('\f'), T('\v') };
		return trim(BasicStringView(spaces, 6));
	}

	template<typename T>
	BasicStringView<T> BasicStringView<T>::trim(BasicStringView set)const noexcept
	{
		return trim_front(set).trim_back(set);
	}

	template<typename T>
	BasicStringView<T> BasicStringView<T>::trim_front()const noexcept
	{
		const T spaces[] = { T(' '), T('\t'), T('\r'), T('\n'), T('\f'), T('\v') };
		return trim_front(BasicStringView(spaces, 6));
	}

	template<typename T>
	BasicStringView<T> BasicStringView<T>::trim_front(BasicStringView set)const noexcept
	{
		Size start = find_first_not_of(set);
		if (start == npos)
		{
			return BasicStringView(data_ + size_, 0);
		}
		return BasicStringView(data_ + start, size_ - start);
	}

	template<typename T>
	BasicStringView<T> BasicStringView<T>::trim_back()const noexcept
	{
		const T spaces[] = { T(' '), T('\t'), T('\r'), T('\n'), T('\f'), T('\v') };
		return trim_back(BasicStringView(spaces, 6));
	}

	template<typename T>
	BasicStringView<T> BasicStringView<T>::trim_back(BasicStringView set)const noexcept
	{
		Size last = find_last_not_of(set);
		if (last == npos)
		{
			return BasicStringView(data_, 0);
		}
		return BasicStringView(data_, last + 1);
	}

	template class BasicStringView<Char>;

	template class BasicStringView<Wchar>;

	template class BasicStringView<Char8>;

	template class BasicStringView<Char16>;

	template class BasicStringView<Char32>;
}