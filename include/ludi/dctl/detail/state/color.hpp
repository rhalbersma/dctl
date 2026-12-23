//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_STATE_COLOR_HPP
#define LUDI_DCTL_DETAIL_STATE_COLOR_HPP

#include <type_traits> // integral_constant
#include <utility>     // to_underlying

namespace ludi::dctl {

enum struct color : unsigned char
{
        black,
        white,
        size,
};

[[nodiscard]] constexpr auto operator!(color c) noexcept
{
        return static_cast<color>(std::to_underlying(c) == 0);
}

template<color C>
using color_ = std::integral_constant<color, C>;

using black_ = color_<color::black>;
using white_ = color_<color::white>;

template<class Color>
using not_ = color_<not Color::value>;

template<color C>
inline constexpr color_<C> color_c{}; // NOLINT(modernize-avoid-c-style-cast): clang-tidy 22 reads the template argument as a cast

inline constexpr auto black_c = color_c<color::black>;
inline constexpr auto white_c = color_c<color::white>;

template<color C>
[[nodiscard]] constexpr auto operator!(color_<C>) noexcept
{
        return color_c<not C>;
}

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_STATE_COLOR_HPP
