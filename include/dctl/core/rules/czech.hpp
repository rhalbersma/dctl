//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_CZECH_HPP
#define DCTL_CORE_RULES_CZECH_HPP

#include <tabula/games/draughts.hpp> // draughts

namespace dctl::core {
namespace block_adl {

// http://www.damweb.cz/pravidla/cdfull.html

struct czech
{
        using board = tabula::draughts::czech;          // 2.1, 2.4
        static constexpr auto is_algebraic_notation     = true;         // 2.6
        static constexpr auto jumpsep                   = ':';

        static constexpr auto is_long_ranged_king       = true;         // 3.9
        static constexpr auto is_backward_pawn_jump     = false;        // 4.1
        static constexpr auto is_modality_precedence    = true;         // 4.14

        static constexpr auto precedence = [](auto const& a) {
                return a.is_with_king();
        };
};

}       // namespace block_adl

using block_adl::czech;

}       // namespace dctl::core

#endif // DCTL_CORE_RULES_CZECH_HPP
