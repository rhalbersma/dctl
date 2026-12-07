//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_MODEL_DETAIL_PATTERN_HPP
#define DCTL_CORE_MODEL_DETAIL_PATTERN_HPP

#include <dctl/core/board/mask.hpp> // basic_mask

namespace dctl::core {

template<class Board, class Direction>
struct move_dest
{
        template<class Set>
        [[nodiscard]] constexpr auto operator()(Set const& from, Set const& dest) const noexcept
        {
                return basic_mask<Board>::step(Direction{}, from) & dest;
        }
};

template<class Board, class Direction>
struct jump_from
{
        template<class Set>
        [[nodiscard]] constexpr auto operator()(Set const& from, Set const& targets, Set const& dest) const noexcept
        {
                return from & basic_mask<Board>::step(Direction{}, targets, -1) & basic_mask<Board>::step(Direction{}, dest, -2);
        }

        template<class Set>
        [[nodiscard]] constexpr auto operator()(Set const& targets, Set const& dest) const noexcept
        {
                return basic_mask<Board>::step(Direction{}, targets, -1) & basic_mask<Board>::step(Direction{}, dest, -2);
        }
};

template<class Board, class Direction>
struct jump_targets
{
        template<class Set>
        [[nodiscard]] constexpr auto operator()(Set const& from, Set const& targets, Set const& dest) const noexcept
        {
                return basic_mask<Board>::step(Direction{}, from) & targets & basic_mask<Board>::step(Direction{}, dest, -1);
        }

        template<class Set>
        [[nodiscard]] constexpr auto operator()(Set const& targets, Set const& dest) const noexcept
        {
                return targets & basic_mask<Board>::step(Direction{}, dest, -1);
        }
};

} // namespace dctl::core

#endif // DCTL_CORE_MODEL_DETAIL_PATTERN_HPP
