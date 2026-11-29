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
			return StringKernel::FindCharacter(reinterpret_cast<const Char*>(data_), size_, static_cast<Char*>(character)) != StringKernel::Npos;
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

	template class BasicStringView<Char>;

	template class BasicStringView<Wchar>;

	template class BasicStringView<Char8>;

	template class BasicStringView<Char16>;

	template class BasicStringView<Char32>;
}