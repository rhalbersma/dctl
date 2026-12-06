//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_FRISIAN_HPP
#define DCTL_CORE_RULES_FRISIAN_HPP

#include <dctl/core/board/direction.hpp> // direction, directions_c
#include <dctl/util/type_traits.hpp>     // board_t, set_t
#include <tabula/games/draughts.hpp>     // draughts
#include <tuple>                         // make_tuple
#include <type_traits>                   // decay_t

namespace dctl::core {
namespace block_adl {

// http://www.friesdammen.nl/dam/pagefr.php?articleID=20
struct frisian
{
        using board = tabula::draughts::frisian;

        static constexpr auto is_backward_pawn_jump     = true;
        static constexpr auto is_long_ranged_king       = true;

        static constexpr auto is_orthogonal_jumps       = true;
        static constexpr auto max_same_king_move        = 3;

        static constexpr auto is_quantity_precedence    = true;
        static constexpr auto is_contents_precedence    = true;
        static constexpr auto is_modality_precedence    = true;

        static constexpr auto pawn_jump_directions = directions_c<direction::E, direction::NE, direction::N, direction::NW, direction::W, direction::SW, direction::S, direction::SE>;
        static constexpr auto king_jump_directions = directions_c<direction::E, direction::NE, direction::N, direction::NW, direction::W, direction::SW, direction::S, direction::SE>;

        static constexpr auto precedence = [](auto const& a) {
                constexpr auto max_captured_pieces = board_t<std::decay_t<decltype(a)>>::bits();
                auto const num_captured_kings = a.num_captured_kings();
                return std::make_tuple(
                        ((a.num_captured_pieces() + num_captured_kings) * max_captured_pieces) - num_captured_kings,
                        a.is_with_king()
                );
        };
};

}       // namespace block_adl

using block_adl::frisian;

}       // namespace dctl::core

#endif // DCTL_CORE_RULES_FRISIAN_HPP
