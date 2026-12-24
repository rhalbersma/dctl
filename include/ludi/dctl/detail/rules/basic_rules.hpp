//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_RULES_BASIC_RULES_HPP
#define LUDI_DCTL_DETAIL_RULES_BASIC_RULES_HPP

#include <ludi/dctl/detail/board/direction.hpp>  // compass, compass_set
#include <ludi/dctl/detail/rules/rules.hpp>      // rules
#include <ludi/dctl/detail/util/type_traits.hpp> // board_t
#include <algorithm>                             // find
#include <cstddef>                               // size_t
#include <cstdint>                               // uint8_t
#include <iterator>                              // distance
#include <tuple>                                 // make_tuple
#include <type_traits>                           // decay_t
#include <utility>                               // index_sequence, make_index_sequence

namespace ludi::dctl {

enum class notation : std::uint8_t
{
        /* zero is reserved */
        algebraic = 1,
        numeric   = 2,
};

// Whether the rules state the criterion.
[[nodiscard]] constexpr auto states(rules const& r, precedence_criterion c) noexcept
        -> bool
{
        return std::ranges::find(r.precedence, c) != r.precedence.end();
}

// The value a criterion takes for a capture.
template<precedence_criterion C>
[[nodiscard]] constexpr auto precedence_value(auto const& a)
{
        using enum precedence_criterion;
        if constexpr (C == quantity) {
                return a.num_captured_pieces();
        } else if constexpr (C == regality) {
                return a.num_captured_kings();
        } else if constexpr (C == modality) {
                return a.is_with_king();
        } else if constexpr (C == priority) {
                // The piece order holds whether the n-th captured piece is a king, and compares lexicographically: the king
                // captured soonest weighs most.
                return a.piece_order();
        } else if constexpr (C == totality) {
                constexpr auto max_captured_pieces = board_t<std::decay_t<decltype(a)>>::squares(); // more than any count of captured kings
                auto const num_captured_kings      = a.num_captured_kings();
                return ((a.num_captured_pieces() + num_captured_kings) * max_captured_pieces) - num_captured_kings;
        } else {
                static_assert(C == rapidity);
                // How far the first captured king is from the end of the piece order: the sooner the more, none for no king.
                auto const& order = a.piece_order();
                return std::ranges::distance(std::ranges::find(order, true), order.end());
        }
}

// The key by which a capture takes precedence over another: its criteria's values, the greater winning.
template<precedence_criterion... Cs>
struct precedence_key
{
        [[nodiscard]] constexpr auto operator()(auto const& a [[maybe_unused]]) const
        {
                return std::make_tuple(precedence_value<Cs>(a)...);
        }
};

// The key of the criteria that rules state, in their order. A function rather than a lambda in basic_rules, on which
// MSVC 2022 fails with an internal compiler error.
template<rules R, std::size_t... I>
[[nodiscard]] constexpr auto make_precedence_key(std::index_sequence<I...> /* unused */) noexcept
        -> precedence_key<R.precedence[I]...>
{
        return {};
}

// The rules a variant states, with the properties the move generator derives from them.
template<rules R>
struct basic_rules
{
        static constexpr auto spec = R;

        static constexpr auto initial_position_gap = R.initial_position_gap;
        static constexpr auto is_long_ranged_king  = R.is_long_ranged_king;
        static constexpr auto is_orthogonal_jumps  = R.is_orthogonal_jumps;
        static constexpr auto max_same_king_move   = R.max_same_king_move;

        static constexpr auto is_backward_pawn_jump = R.is_backward_pawn_jump;
        static constexpr auto is_superior_rank_jump = R.is_superior_rank_jump;
        static constexpr auto is_land_behind_piece  = R.is_land_behind_piece;
        static constexpr auto is_halt_behind_king   = R.is_halt_behind_king;
        static constexpr auto is_occupied_origin    = R.is_occupied_origin;
        static constexpr auto is_passing_capture    = R.is_passing_capture;
        static constexpr auto is_passing_promotion  = R.is_passing_promotion;
        // Whether the rules state each criterion.
        static constexpr auto is_quantity_precedence = states(R, precedence_criterion::quantity);
        static constexpr auto is_regality_precedence = states(R, precedence_criterion::regality);
        static constexpr auto is_modality_precedence = states(R, precedence_criterion::modality);
        static constexpr auto is_priority_precedence = states(R, precedence_criterion::priority);
        static constexpr auto is_totality_precedence = states(R, precedence_criterion::totality);
        static constexpr auto is_rapidity_precedence = states(R, precedence_criterion::rapidity);

        // What a capture tracks for its criteria: how many kings it takes, and in which order.
        static constexpr auto tracks_num_captured_kings = is_regality_precedence or is_totality_precedence;
        static constexpr auto tracks_piece_order        = is_priority_precedence or is_rapidity_precedence;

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

        static constexpr auto is_trivial_precedence = R.precedence.empty();

        static constexpr auto precedence = make_precedence_key<R>(std::make_index_sequence<R.precedence.size()>{});

        static constexpr auto pawn_move_directions = compass_set{compass::NE, compass::NW};

        static constexpr auto pawn_jump_directions =
                R.is_orthogonal_jumps     ? compass_set{compass::E, compass::NE, compass::N, compass::NW, compass::W, compass::SW, compass::S, compass::SE}
                : R.is_backward_pawn_jump ? compass_set{compass::NE, compass::NW, compass::SW, compass::SE}
                                          : compass_set{compass::NE, compass::NW};

        static constexpr auto king_move_directions = compass_set{compass::NE, compass::NW, compass::SW, compass::SE};

        static constexpr auto king_jump_directions =
                R.is_orthogonal_jumps ? compass_set{compass::E, compass::NE, compass::N, compass::NW, compass::W, compass::SW, compass::S, compass::SE}
                                      : compass_set{compass::NE, compass::NW, compass::SW, compass::SE};
};

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_RULES_BASIC_RULES_HPP
