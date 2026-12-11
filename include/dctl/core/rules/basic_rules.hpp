//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_BASIC_RULES_HPP
#define DCTL_CORE_RULES_BASIC_RULES_HPP

#include <dctl/core/board/direction.hpp> // direction, directions_c
#include <dctl/core/rules/rules.hpp>     // rules
#include <dctl/util/type_traits.hpp>     // board_t
#include <cstdint>                       // uint8_t
#include <tuple>                         // make_tuple
#include <type_traits>                   // decay_t

namespace dctl::core {

enum class notation : std::uint8_t
{
        /* zero is reserved */
        algebraic = 1,
        numeric   = 2,
};

// The rules a variant states, with the properties the move generator derives from them.
template<rules R>
struct basic_rules
{
        static constexpr auto spec = R;

        static constexpr auto initial_position_gap = R.initial_position_gap;
        static constexpr auto is_long_ranged_king  = R.is_long_ranged_king;
        static constexpr auto is_orthogonal_jumps  = R.is_orthogonal_jumps;
        static constexpr auto max_same_king_move   = R.max_same_king_move;

        static constexpr auto is_backward_pawn_jump  = R.is_backward_pawn_jump;
        static constexpr auto is_superior_rank_jump  = R.is_superior_rank_jump;
        static constexpr auto is_land_behind_piece   = R.is_land_behind_piece;
        static constexpr auto is_halt_behind_king    = R.is_halt_behind_king;
        static constexpr auto is_passing_capture     = R.is_passing_capture;
        static constexpr auto is_passing_promotion   = R.is_passing_promotion;
        static constexpr auto is_quantity_precedence = R.is_quantity_precedence;
        static constexpr auto is_contents_precedence = R.is_contents_precedence;
        static constexpr auto is_modality_precedence = R.is_modality_precedence;
        static constexpr auto is_ordering_precedence = R.is_ordering_precedence;

        static constexpr auto max_repetitions      = R.max_repetitions;
        static constexpr auto max_reversible_moves = R.max_reversible_moves;

        static constexpr auto is_algebraic_notation = R.is_algebraic_notation;
        static constexpr auto pushsep               = R.pushsep;
        static constexpr auto jumpsep               = R.jumpsep;

        static constexpr auto notation = R.is_algebraic_notation ? notation::algebraic : notation::numeric;

        static constexpr auto is_restricted_king_move        = R.max_same_king_move != 0;
        static constexpr auto is_restricted_reversible_moves = R.max_reversible_moves != 0;

        static constexpr auto is_reverse_king_jump = R.is_long_ranged_king and R.is_passing_capture;

        static constexpr auto large_jump =
                ((R.is_orthogonal_jumps and R.is_backward_pawn_jump) or
                 (R.is_orthogonal_jumps and is_reverse_king_jump) or
                 (is_reverse_king_jump and R.is_backward_pawn_jump))
                        ? 3
                        : 4;

        static constexpr auto is_unambiguous_pawn_jump =
                not(R.is_backward_pawn_jump or R.is_passing_promotion or (R.is_orthogonal_jumps and is_reverse_king_jump));

        static constexpr auto is_trivial_precedence =
                not(R.is_quantity_precedence or R.is_contents_precedence or R.is_modality_precedence or R.is_ordering_precedence);

        // The key by which a capture takes precedence over another, from the precedence rules the variant states.
        static constexpr auto precedence = [] -> auto {
                constexpr auto q = R.is_quantity_precedence;
                constexpr auto c = R.is_contents_precedence;
                constexpr auto m = R.is_modality_precedence;
                constexpr auto o = R.is_ordering_precedence;
                if constexpr (not q and not c and not m and not o) {
                        return [](auto const&) { return std::make_tuple(); };
                } else if constexpr (q and not c and not m and not o) {
                        return [](auto const& a) { return a.num_captured_pieces(); };
                } else if constexpr (not q and not c and m and not o) {
                        return [](auto const& a) { return a.is_with_king(); };
                } else if constexpr (q and c and not m and not o) {
                        return [](auto const& a) { return std::make_tuple(a.num_captured_pieces(), a.num_captured_kings()); };
                } else if constexpr (q and c and m and not o) {
                        // A king counts as two pieces, and at equal count the capture with fewer kings takes precedence.
                        return [](auto const& a) {
                                constexpr auto max_captured_pieces = board_t<std::decay_t<decltype(a)>>::bits();
                                auto const num_captured_kings      = a.num_captured_kings();
                                return std::make_tuple(
                                        ((a.num_captured_pieces() + num_captured_kings) * max_captured_pieces) - num_captured_kings,
                                        a.is_with_king()
                                );
                        };
                } else {
                        static_assert(q and c and m and o, "no variant states this combination of precedence rules");
                        return [](auto const& a) { return std::make_tuple(a.num_captured_pieces(), a.is_with_king(), a.num_captured_kings(), a.piece_order()); };
                }
        }();

        static constexpr auto pawn_move_directions = directions_c<direction::NE, direction::NW>;

        static constexpr auto pawn_jump_directions = [] -> auto {
                if constexpr (R.is_orthogonal_jumps) {
                        return directions_c<direction::E, direction::NE, direction::N, direction::NW, direction::W, direction::SW, direction::S, direction::SE>;
                } else if constexpr (R.is_backward_pawn_jump) {
                        return directions_c<direction::NE, direction::NW, direction::SW, direction::SE>;
                } else {
                        return directions_c<direction::NE, direction::NW>;
                }
        }();

        static constexpr auto king_move_directions = directions_c<direction::NE, direction::NW, direction::SW, direction::SE>;

        static constexpr auto king_jump_directions = [] -> auto {
                if constexpr (R.is_orthogonal_jumps) {
                        return directions_c<direction::E, direction::NE, direction::N, direction::NW, direction::W, direction::SW, direction::S, direction::SE>;
                } else {
                        return directions_c<direction::NE, direction::NW, direction::SW, direction::SE>;
                }
        }();
};

} // namespace dctl::core

#endif // DCTL_CORE_RULES_BASIC_RULES_HPP
