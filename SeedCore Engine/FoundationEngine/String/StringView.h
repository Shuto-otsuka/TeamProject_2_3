#pragma once

namespace SeedCore
{
	template<typename T>
	class BasicStringView
	{
		SC_STATIC_ASSERT((std::same_as<T, Char> || std::same_as<T, Wchar> || std::same_as<T, Char8> || std::same_as<T, Char16> || std::same_as<T, Char32>), "BasicStringView に使える型は Char / Wchar / Char8 / Char16 / Char32 だけです");

	public:
		using traits_type = std::char_traits<T>;

		using value_type = T;

		using pointer = T*;

		using const_pointer = const T*;

		using reference = T&;

		using const_reference = const T&;

		using const_iterator = const T*;

		using iterator = const_iterator;

		using const_reverse_iterator = std::reverse_iterator<const_iterator>;

		using reverse_iterator = const_reverse_iterator;

		using size_type = Size;

		using difference_type = std::ptrdiff_t;

		SC_CONSTEX Size npos = static_cast<Size>(-1);

	public:
		constexpr BasicStringView()noexcept = default;

		constexpr BasicStringView(const T* data, Size size)noexcept :data_(data), size_(size)
		{
			/// No Code
		}

		constexpr BasicStringView(const T* data)noexcept :data_(data), size_(traits_type::length(data))
		{
			/// No Code
		}

		template<std::contiguous_iterator Iterator, std::sized_sentinel_for<Iterator> End>
			requires std::same_as<std::iter_value_t<Iterator>, T> && (!std::convertible_to<End, Size>)
		constexpr BasicStringView(Iterator first, End last) :data_(std::to_address(first)), size_(static_cast<Size>(last - first))
		{
			/// No Code
		}

		constexpr BasicStringView(std::basic_string_view<T> view)noexcept :data_(view.data()), size_(view.size())
		{
			/// No Code
		}

		constexpr BasicStringView(const std::basic_string<T>& text)noexcept :data_(text.data()), size_(text.size())
		{
			/// No Code
		}

		BasicStringView(std::nullptr_t) = delete;

	public:
		constexpr operator std::basic_string_view<T>()const noexcept
		{
			return std::basic_string_view<T>(data_, size_);
		}

	public:
		NODISCARD constexpr const_iterator begin()const noexcept
		{
			return data_;
		}

		NODISCARD constexpr const_iterator end()const noexcept
		{
			return data_ + size_;
		}

		NODISCARD constexpr const_iterator cbegin()const noexcept
		{
			return data_;
		}

		NODISCARD constexpr const_iterator cend()const noexcept
		{
			return data_ + size_;
		}

		NODISCARD constexpr const_reverse_iterator rbegin()const noexcept
		{
			return const_reverse_iterator(end());
		}

		NODISCARD constexpr const_reverse_iterator rend()const noexcept
		{
			return const_reverse_iterator(begin());
		}

		NODISCARD constexpr const_reverse_iterator crbegin()const noexcept
		{
			return const_reverse_iterator(end());
		}

		NODISCARD constexpr const_reverse_iterator crend()const noexcept
		{
			return const_reverse_iterator(begin());
		}

	public:
		NODISCARD constexpr const_reference operator[](Size index)const noexcept
		{
			return data_[index];
		}

		NODISCARD SEEDCORE_API const_reference at(Size index)const;

		NODISCARD constexpr const_reference front()const noexcept
		{
			return data_[0];
		}

		NODISCARD constexpr const_reference back()const noexcept
		{
			return data_[size_ - 1];
		}

		NODISCARD constexpr const_pointer data()const noexcept
		{
			return data_;
		}

	public:
		NODISCARD constexpr Size size()const noexcept
		{
			return size_;
		}

		NODISCARD constexpr Size length()const noexcept
		{
			return size_;
		}

		NODISCARD constexpr Size max_size()const noexcept
		{
			return npos / sizeof(T);
		}

		NODISCARD constexpr Bool empty()const noexcept
		{
			return size_ == 0;
		}

	public:
		constexpr void remove_prefix(Size count)noexcept
		{
			data_ += count;
			size_ -= count;
		}

		constexpr void remove_suffix(Size count)noexcept
		{
			size_ -= count;
		}

		constexpr void swap(BasicStringView& other)noexcept
		{
			std::swap(data_, other.data_);
			std::swap(size_, other.size_);
		}

	public:
		NODISCARD SEEDCORE_API BasicStringView substr(Size position = 0, Size count = npos)const;

		SEEDCORE_API Size copy(T* destination, Size count, Size position = 0)const;

	public:
		NODISCARD SEEDCORE_API Int compare(BasicStringView other)const noexcept;

		NODISCARD SEEDCORE_API Int compare(Size position, Size count, BasicStringView other)const;

		NODISCARD SEEDCORE_API Int compare(Size position, Size count, BasicStringView other, Size otherPosition, Size otherCount)const;

		NODISCARD SEEDCORE_API Int compare(const T* other)const;

		NODISCARD SEEDCORE_API Int compare(Size position, Size count, const T* other)const;

		NODISCARD SEEDCORE_API Int compare(Size position, Size count, const T* other, Size otherCount)const;

	public:
		NODISCARD SEEDCORE_API Bool starts_with(BasicStringView other)const noexcept;

		NODISCARD SEEDCORE_API Bool starts_with(T character)const noexcept;

		NODISCARD SEEDCORE_API Bool starts_with(const T* other)const;

		NODISCARD SEEDCORE_API Bool ends_with(BasicStringView other)const noexcept;

		NODISCARD SEEDCORE_API Bool ends_with(T character)const noexcept;

		NODISCARD SEEDCORE_API Bool ends_with(const T* other)const;

		NODISCARD SEEDCORE_API Bool contains(BasicStringView other)const noexcept;

		NODISCARD SEEDCORE_API Bool contains(T character)const noexcept;

		NODISCARD SEEDCORE_API Bool contains(const T* other)const;

	public:
		NODISCARD SEEDCORE_API Size find(BasicStringView other, Size position = 0)const noexcept;

		NODISCARD SEEDCORE_API Size find(T character, Size position = 0)const noexcept;

		NODISCARD SEEDCORE_API Size find(const T* other, Size position, Size count)const;

		NODISCARD SEEDCORE_API Size find(const T* other, Size position = 0)const;

		NODISCARD SEEDCORE_API Size rfind(BasicStringView other, Size position = npos)const noexcept;

		NODISCARD SEEDCORE_API Size rfind(T character, Size position = npos)const noexcept;

		NODISCARD SEEDCORE_API Size rfind(const T* other, Size position, Size count)const;

		NODISCARD SEEDCORE_API Size rfind(const T* other, Size position = npos)const;

		NODISCARD SEEDCORE_API Size find_first_of(BasicStringView other, Size position = 0)const noexcept;

		NODISCARD SEEDCORE_API Size find_first_of(T character, Size position = 0)const noexcept;

		NODISCARD SEEDCORE_API Size find_first_of(const T* other, Size position, Size count)const;

		NODISCARD SEEDCORE_API Size find_first_of(const T* other, Size position = 0)const;

		NODISCARD SEEDCORE_API Size find_last_of(BasicStringView other, Size position = npos)const noexcept;

		NODISCARD SEEDCORE_API Size find_last_of(T character, Size position = npos)const noexcept;

		NODISCARD SEEDCORE_API Size find_last_of(const T* other, Size position, Size count)const;

		NODISCARD SEEDCORE_API Size find_last_of(const T* other, Size position = npos)const;

		NODISCARD SEEDCORE_API Size find_first_not_of(BasicStringView other, Size position = 0)const noexcept;

		NODISCARD SEEDCORE_API Size find_first_not_of(T character, Size position = 0)const noexcept;

		NODISCARD SEEDCORE_API Size find_first_not_of(const T* other, Size position, Size count)const;

		NODISCARD SEEDCORE_API Size find_first_not_of(const T* other, Size position = 0)const;

		NODISCARD SEEDCORE_API Size find_last_not_of(BasicStringView other, Size position = npos)const noexcept;

		NODISCARD SEEDCORE_API Size find_last_not_of(T character, Size position = npos)const noexcept;

		NODISCARD SEEDCORE_API Size find_last_not_of(const T* other, Size position, Size count)const;

		NODISCARD SEEDCORE_API Size find_last_not_of(const T* other, Size position = npos)const;

	public:
		NODISCARD SEEDCORE_API Uint32 hash()const noexcept;

		NODISCARD SEEDCORE_API Bool is_ascii()const noexcept;

		NODISCARD SEEDCORE_API Bool is_utf8()const noexcept requires(sizeof(T) == 1);

		NODISCARD SEEDCORE_API Size count()const noexcept;

		NODISCARD SEEDCORE_API Bool equal_fold(BasicStringView other)const noexcept;

		NODISCARD SEEDCORE_API Int compare_fold(BasicStringView other)const noexcept;

	public:
		NODISCARD SEEDCORE_API BasicStringView trim()const noexcept;

		NODISCARD SEEDCORE_API BasicStringView trim(BasicStringView set)const noexcept;

		NODISCARD SEEDCORE_API BasicStringView trim_front()const noexcept;

		NODISCARD SEEDCORE_API BasicStringView trim_front(BasicStringView set)const noexcept;
		
		NODISCARD SEEDCORE_API BasicStringView trim_back()const noexcept;

		NODISCARD SEEDCORE_API BasicStringView trim_back(BasicStringView set)const noexcept;

	public:
		NODISCARD constexpr auto split(T separator)const
		{
			return std::views::split(*this, separator) | std::views::transform([](std::ranges::subrange<const T*> part) { return BasicStringView(part.begin(), part.end()); });
		}

		NODISCARD constexpr auto split(BasicStringView separator)const
		{
			return std::views::split(*this, separator) | std::views::transform([](std::ranges::subrange<const T*> part) { return BasicStringView(part.begin(), part.end()); });
		}

	public:
		template<typename Number>
			requires (sizeof(T) == 1 && (std::integral<Number> || std::floating_point<Number>) && !std::same_as<Number, Bool>)
		NODISCARD std::optional<Number> parse()const noexcept
		{
			Number value = Number();
			const Char* first = reinterpret_cast<const Char*>(data_);
			const Char* last = first + size_;
			std::from_chars_result result = std::from_chars(first, last, value);
			if (result.ec != std::errc() || result.ptr != last)
			{
				return std::nullopt;
			}
			return value;
		}

	public:
		NODISCARD friend constexpr Bool operator==(BasicStringView left, BasicStringView right)noexcept
		{
			return left.size_ == right.size_ && traits_type::compare(left.data_, right.data_, left.size_) == 0;
		}

		NODISCARD friend std::strong_ordering operator<=>(BasicStringView left, BasicStringView right)noexcept
		{
			return left.compare(right) <=> 0;
		}

		template<typename Other>
			requires std::same_as<Other, std::basic_string_view<T>>
		NODISCARD friend constexpr Bool operator==(BasicStringView left, Other right)noexcept
		{
			return left == BasicStringView(right);
		}

		template<typename Other>
			requires std::same_as<Other, std::basic_string_view<T>>
		NODISCARD friend std::strong_ordering operator<=>(BasicStringView left, Other right)noexcept
		{
			return left.compare(BasicStringView(right)) <=> 0;
		}

	private:
		SC_CONSTEX T zero_ = T();

		const T* data_ = nullptr;

		Size size_ = 0;
	};

	extern template class BasicStringView<Char>;

	extern template class BasicStringView<Wchar>;

	extern template class BasicStringView<Char8>;

	extern template class BasicStringView<Char16>;

	extern template class BasicStringView<Char32>;

	using StringView = BasicStringView<Char>;

	using WideStringView = BasicStringView<Wchar>;
}

namespace std
{
	template<typename T>
	struct hash<SeedCore::BasicStringView<T>>
	{
		NODISCARD SeedCore::Size operator()(SeedCore::BasicStringView<T> view)const noexcept
		{
			return view.hash();
		}
	};

	namespace ranges
	{
		template<typename T>
		inline constexpr bool enable_borrowed_range<SeedCore::BasicStringView<T>> = true;

		template<typename T>
		inline constexpr bool enable_view<SeedCore::BasicStringView<T>> = true;
	}
}