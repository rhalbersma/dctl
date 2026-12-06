//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_RUSSIAN_HPP
#define DCTL_CORE_RULES_RUSSIAN_HPP

#include <dctl/core/board/direction.hpp> // direction, directions_c

namespace dctl::core {
namespace block_adl {

// http://www.shashist.ru/kodeks/kodeks2004.doc
struct russian
{
        static constexpr auto is_long_ranged_king = true;       // 1.4.5

        static constexpr auto is_backward_pawn_jump = true;     // 1.5.3
        static constexpr auto is_passing_promotion = true;      // 1.5.15

        static constexpr auto pawn_jump_directions = directions_c<direction::NE, direction::NW, direction::SW, direction::SE>;

        static constexpr auto is_algebraic_notation = true;
        static constexpr auto jumpsep = ':';
};

}       // namespace block_adl

using block_adl::russian;
using shashki = russian;

}       // namespace dctl::core

#endif // DCTL_CORE_RULES_RUSSIAN_HPP
