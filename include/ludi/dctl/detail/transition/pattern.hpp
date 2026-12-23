//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_TRANSITION_PATTERN_HPP
#define LUDI_DCTL_DETAIL_TRANSITION_PATTERN_HPP

#include <ludi/dctl/detail/board/direction.hpp> // direction
#include <ludi/dctl/detail/board/mask.hpp>      // basic_mask

namespace ludi::dctl {

// The squares a step along a direction reaches from a set, among the destinations.
template<class Board, class Set>
[[nodiscard]] constexpr auto move_dest(direction const dir, Set const& from, Set const& dest) noexcept
        -> Set
{
        return basic_mask<Board>::step(dir, from) & dest;
}

// The squares from which a jump along a direction takes a target and lands on a destination.
template<class Board, class Set>
[[nodiscard]] constexpr auto jump_from(direction const dir, Set const& targets, Set const& dest) noexcept
        -> Set
{
        return basic_mask<Board>::step(dir, targets, -1) & basic_mask<Board>::step(dir, dest, -2);
}

template<class Board, class Set>
[[nodiscard]] constexpr auto jump_from(direction const dir, Set const& from, Set const& targets, Set const& dest) noexcept
        -> Set
{
        return from & jump_from<Board>(dir, targets, dest);
}

// The targets a jump along a direction takes, landing on a destination.
template<class Board, class Set>
[[nodiscard]] constexpr auto jump_targets(direction const dir, Set const& targets, Set const& dest) noexcept
        -> Set
{
        return targets & basic_mask<Board>::step(dir, dest, -1);
}

template<class Board, class Set>
[[nodiscard]] constexpr auto jump_targets(direction const dir, Set const& from, Set const& targets, Set const& dest) noexcept
        -> Set
{
        return basic_mask<Board>::step(dir, from) & jump_targets<Board>(dir, targets, dest);
}

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_TRANSITION_PATTERN_HPP
