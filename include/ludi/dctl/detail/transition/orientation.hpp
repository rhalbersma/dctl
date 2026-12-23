//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_TRANSITION_ORIENTATION_HPP
#define LUDI_DCTL_DETAIL_TRANSITION_ORIENTATION_HPP

#include <ludi/dctl/detail/board/direction.hpp> // compass, reverse

namespace ludi::dctl {

// Toward the far side for white, whose pieces start on the lowest ranks.
[[nodiscard]] constexpr auto is_up(compass d) noexcept
        -> bool
{
        return d == compass::NW or d == compass::N or d == compass::NE;
}

// The compass as seen by the side that moves: black faces the other way, as does a generator run backward.
template<bool IsReversed>
[[nodiscard]] constexpr auto oriented(compass d) noexcept
        -> compass
{
        return IsReversed ? reverse(d) : d;
}

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_TRANSITION_ORIENTATION_HPP
