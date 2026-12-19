#pragma once

#include "REX/BASE.h"
#pragma once

#include <algorithm>
#include <type_traits>
#include <compare>
#include <functional>

namespace Core
{
	template <class E, class U = std::underlying_type_t<E>>
	class BEnum
	{
		U _impl{ 0 };
	public:
		using enum_type = E;
		using underlying_type = U;

		static_assert(std::is_enum_v<E>, "BEnum<E, ...> must be an enum");
		static_assert(std::is_integral_v<U>, "BEnum<..., U> must be an integral");

		constexpr BEnum() noexcept = default;
		constexpr BEnum(const BEnum&) noexcept = default;
		constexpr BEnum(BEnum&&) noexcept = default;

		template <class U2>
		constexpr BEnum(BEnum<E, U2> a_rhs) noexcept :
			_impl(static_cast<U>(a_rhs.get()))
		{}

		constexpr BEnum(E a_value) noexcept :
			_impl(static_cast<U>(a_value))
		{}

		~BEnum() noexcept = default;

		constexpr BEnum& operator=(const BEnum&) noexcept = default;
		constexpr BEnum& operator=(BEnum&&) noexcept = default;

		template <class U2>
		constexpr BEnum& operator=(BEnum<E, U2> a_rhs) noexcept
		{
			_impl = static_cast<U>(a_rhs.get());
			return *this;
		}

		constexpr BEnum& operator=(E a_value) noexcept
		{
			_impl = static_cast<U>(a_value);
			return *this;
		}

		[[nodiscard]] explicit constexpr operator bool() const noexcept { return _impl != static_cast<U>(0); }

		[[nodiscard]] constexpr E operator*() const noexcept { return get(); }
		[[nodiscard]] constexpr E get() const noexcept { return static_cast<E>(_impl); }
		[[nodiscard]] constexpr U underlying() const noexcept { return _impl; }

		constexpr void set(E a_value) noexcept { _impl = static_cast<U>(a_value); }
		constexpr void set_underlying(U a_value) noexcept { _impl = a_value; }

		[[nodiscard]] constexpr bool equals(E a_value) const noexcept
		{
			return _impl == static_cast<U>(a_value);
		}

		[[nodiscard]] constexpr bool any_of(std::initializer_list<E> a_values) const noexcept
		{
			return std::any_of(a_values.begin(), a_values.end(),
				[this](E a_value) noexcept { return _impl == static_cast<U>(a_value); });
		}

		[[nodiscard]] friend constexpr std::strong_ordering operator<=>(BEnum a_lhs, BEnum a_rhs) noexcept
		{
			return a_lhs._impl <=> a_rhs._impl;
		}
		[[nodiscard]] friend constexpr std::strong_ordering operator<=>(BEnum a_lhs, E a_rhs) noexcept
		{
			return a_lhs._impl <=> static_cast<U>(a_rhs);
		}

		friend constexpr bool operator==(BEnum a_lhs, BEnum a_rhs) noexcept { return a_lhs._impl == a_rhs._impl; }
		friend constexpr bool operator==(BEnum a_lhs, E a_rhs) noexcept { return a_lhs._impl == static_cast<U>(a_rhs); }
		friend constexpr bool operator==(E a_lhs, BEnum a_rhs) noexcept { return static_cast<U>(a_lhs) == a_rhs._impl; }
		friend constexpr bool operator!=(BEnum a_lhs, BEnum a_rhs) noexcept { return !(a_lhs == a_rhs); }
		friend constexpr bool operator!=(BEnum a_lhs, E a_rhs) noexcept { return !(a_lhs == a_rhs); }
		friend constexpr bool operator!=(E a_lhs, BEnum a_rhs) noexcept { return !(a_lhs == a_rhs); }

		constexpr BEnum& operator++() noexcept { _impl = static_cast<U>(_impl + 1); return *this; }
		constexpr BEnum operator++(int) noexcept { const BEnum tmp(*this); ++(*this); return tmp; }
		constexpr BEnum& operator--() noexcept { _impl = static_cast<U>(_impl - 1); return *this; }
		constexpr BEnum operator--(int) noexcept { const BEnum tmp(*this); --(*this); return tmp; }

		constexpr BEnum& operator|=(E a_rhs) noexcept { _impl |= static_cast<U>(a_rhs); return *this; }
		constexpr BEnum& operator&=(E a_rhs) noexcept { _impl &= static_cast<U>(a_rhs); return *this; }
		constexpr BEnum& operator^=(E a_rhs) noexcept { _impl ^= static_cast<U>(a_rhs); return *this; }
		[[nodiscard]] constexpr BEnum operator|(E a_rhs) const noexcept { return BEnum(static_cast<E>(_impl | static_cast<U>(a_rhs))); }
		[[nodiscard]] constexpr BEnum operator&(E a_rhs) const noexcept { return BEnum(static_cast<E>(_impl & static_cast<U>(a_rhs))); }
		[[nodiscard]] constexpr BEnum operator^(E a_rhs) const noexcept { return BEnum(static_cast<E>(_impl ^ static_cast<U>(a_rhs))); }
		[[nodiscard]] constexpr BEnum operator~() const noexcept { return BEnum(static_cast<E>(~_impl)); }
	};

	template <class... Args>
	BEnum(Args...) -> BEnum<std::common_type_t<Args...>, std::underlying_type_t<std::common_type_t<Args...>>>;
}

template <class E, class U>
struct std::hash<Core::BEnum<E, U>>
{
	[[nodiscard]] std::size_t operator()(const Core::BEnum<E, U>& a_value) const noexcept
	{
		return std::hash<U>()(a_value.underlying());
	}
};

namespace REX
{
	template <
		class E,
		class U = std::underlying_type_t<E>>
	class [[deprecated("Renamed to 'REX::TEnum'")]] Enum :
		public TEnum<E, U>
	{
		using super = TEnum<E, U>;

	public:
		using enum_type = E;
		using underlying_type = U;

		using super::super;
		using super::operator=;
		using super::operator*;
	};

#pragma warning(push)
#pragma warning(disable: 4996)

	template <class... Args>
	Enum(Args...) -> Enum<
					  std::common_type_t<Args...>,
					  std::underlying_type_t<
						  std::common_type_t<Args...>>>;

#pragma warning(pop)
}
