//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_UTIL_UNITS_HPP
#define LUDI_DCTL_DETAIL_UTIL_UNITS_HPP

namespace ludi::dctl::inline literals::inline iec_literals {

inline constexpr auto kibi_bits = 10U;

constexpr auto operator""_KiB(unsigned long long n) noexcept
{
        return n << kibi_bits;
}

constexpr auto operator""_MiB(unsigned long long n) noexcept
{
        return n << (2 * kibi_bits);
}

constexpr auto operator""_GiB(unsigned long long n) noexcept
{
        return n << (3 * kibi_bits);
}

} // namespace ludi::dctl::inline literals::inline iec_literals

#endif // LUDI_DCTL_DETAIL_UTIL_UNITS_HPP
