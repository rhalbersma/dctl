//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_MODEL_DETAIL_ORIENTATION_HPP
#define DCTL_CORE_MODEL_DETAIL_ORIENTATION_HPP

#include <dctl/core/board/direction.hpp>        // direction, reverse

namespace dctl::core {

// Toward the far side for white, whose pieces start on the lowest ranks.
[[nodiscard]] constexpr auto is_up(direction d) noexcept
        -> bool
{
        return d == direction::NW || d == direction::N || d == direction::NE;
}

// The direction as seen by the side that moves: black faces the other way, as does a generator run backward.
template<bool IsReversed>
[[nodiscard]] constexpr auto oriented(direction d) noexcept
        -> direction
{
        return IsReversed ? reverse(d) : d;
}

}       // namespace dctl::core

#endif // DCTL_CORE_MODEL_DETAIL_ORIENTATION_HPP
