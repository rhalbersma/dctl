//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_UI_BASIC_TOKEN_SET_HPP
#define LUDI_DCTL_DETAIL_UI_BASIC_TOKEN_SET_HPP

#include <array> // array

namespace ludi::dctl {
namespace detail {

// Of ASCII, whatever the locale, and in constant expressions, where <cctype> does not go.
inline constexpr auto case_distance = 'a' - 'A';

[[nodiscard]] constexpr auto is_upper(char c) noexcept
        -> bool
{
        return 'A' <= c and c <= 'Z';
}

[[nodiscard]] constexpr auto to_lower(char c) noexcept
        -> char
{
        return is_upper(c) ? static_cast<char>(c + case_distance) : c;
}

[[nodiscard]] constexpr auto to_upper(char c) noexcept
        -> char
{
        return 'a' <= c and c <= 'z' ? static_cast<char>(c - case_distance) : c;
}

[[nodiscard]] constexpr auto is_letter(char c) noexcept
        -> bool
{
        return is_upper(to_upper(c));
}

} // namespace detail

// The letters of the two colors, in either case, and the character of an empty square.
template<char Black, char White, char Empty>
        requires (detail::is_letter(Black) and detail::is_letter(White))
struct basic_token_set
{
        static constexpr auto black = Black;
        static constexpr auto white = White;
        static constexpr auto empty = Empty;

        static constexpr auto color = std::array{
                black,
                white,
        };

        static constexpr auto pawns = std::array{
                detail::to_lower(black),
                detail::to_lower(white),
        };

        static constexpr auto kings = std::array{
                detail::to_upper(black),
                detail::to_upper(white),
        };
};

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_UI_BASIC_TOKEN_SET_HPP
