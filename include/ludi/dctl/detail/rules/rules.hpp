//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_RULES_RULES_HPP
#define LUDI_DCTL_DETAIL_RULES_RULES_HPP

namespace ludi::dctl {

// The rules of a draughts variant as its rulebook states them, each defaulting to the most common choice.
struct rules
{
        // The movement
        int initial_position_gap = 2;
        bool is_long_ranged_king = false;
        bool is_orthogonal_jumps = false;
        int max_same_king_move   = 0;

        // The capture
        bool is_backward_pawn_jump  = false;
        bool is_superior_rank_jump  = false;
        bool is_land_behind_piece   = false;
        bool is_halt_behind_king    = false;
        bool is_occupied_origin     = false;
        bool is_passing_capture     = false;
        bool is_passing_promotion   = false;
        bool is_quantity_precedence = false;
        bool is_contents_precedence = false;
        bool is_modality_precedence = false;
        bool is_ordering_precedence = false;

        // The draw, where 0 states no limit
        int max_repetitions      = 0;
        int max_reversible_moves = 0;

        // The notation
        bool is_algebraic_notation = false;
        char pushsep               = '-';
        char jumpsep               = 'x';

        [[nodiscard]] friend auto operator==(rules const&, rules const&) -> bool = default;
};

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_RULES_RULES_HPP
