//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_GAME_DRAW_HPP
#define LUDI_DCTL_DETAIL_GAME_DRAW_HPP

#include <ludi/dctl/detail/board/mask.hpp>  // basic_mask
#include <ludi/dctl/detail/game/draws.hpp>  // draws, endgame, main_diagonal
#include <ludi/dctl/detail/state/color.hpp> // black_c, white_c
#include <ludi/dctl/detail/state/piece.hpp> // king_c
#include <algorithm>                        // all_of, any_of, find_if, max
#include <type_traits>                      // remove_cvref_t

namespace ludi::dctl::detail {

// A capture or a move by a pawn leaves states that no later action returns to.
[[nodiscard]] constexpr auto is_reversible(auto const& action) noexcept
        -> bool
{
        return action.is_with_king() and not action.is_jump();
}

// A state can occur again after 4, 6, 8 and so on moves of both sides together. After an odd number the other side is to move,
// and after 2 each side has just moved a king away from where it was.
inline constexpr auto min_repetition_moves  = 4;
inline constexpr auto repetition_moves_step = 2;

// Whether a state belongs to a kind of endgame with a limit.
[[nodiscard]] constexpr auto is_endgame(endgame const& e, auto const& s) noexcept
        -> bool
{
        using mask_type = basic_mask<typename std::remove_cvref_t<decltype(s)>::board_type>;

        auto const is_against = [&](auto lone) -> bool {
                if (s.num_pieces(lone) != 1 or s.num_pieces(lone, king_c) != 1) {
                        return false;
                }
                auto const num_pieces = static_cast<int>(s.num_pieces(not lone));
                auto const num_kings  = static_cast<int>(s.num_pieces(not lone, king_c));
                if (num_pieces > e.num_pieces or num_pieces < e.min_pieces or num_kings < e.min_kings) {
                        return false;
                }
                auto const is_held_by = [&](auto side) -> bool { return not(s.pieces(side, king_c) & mask_type::main_diagonal).empty(); };
                return e.held_by == main_diagonal::anyone or (e.held_by == main_diagonal::lone_king ? is_held_by(lone) : is_held_by(not lone));
        };
        return is_against(black_c) or is_against(white_c);
}

// How many reversible moves in a row may lead to a state, or 0 where there is no limit.
[[nodiscard]] constexpr auto max_reversible_moves(draws const& d, auto const& s) noexcept
        -> int
{
        if (d.max_side_pieces != 0 and std::max(s.num_pieces(black_c), s.num_pieces(white_c)) > static_cast<decltype(s.num_pieces(black_c))>(d.max_side_pieces)) {
                return 0;
        }
        auto const is_exempt = std::ranges::any_of(d.endgames, [&](auto const& e) -> bool { return e.is_exclusive and is_endgame(e, s); });
        return is_exempt ? 0 : d.max_reversible_moves;
}

// How many moves in a row may lead to a state without a change of the material, or 0 where there is no limit.
[[nodiscard]] constexpr auto max_balance_moves(draws const& d, auto const& s) noexcept
        -> int
{
        if (d.balances.front().num_pieces == 0 or s.num_pieces(black_c, king_c) == 0 or s.num_pieces(white_c, king_c) == 0) {
                return 0;
        }
        auto const num_pieces = static_cast<int>(s.num_pieces(black_c) + s.num_pieces(white_c));
        auto const* const b   = std::ranges::find_if(d.balances, [&](auto const& x) -> bool { return num_pieces <= x.num_pieces; });
        return b != d.balances.end() ? b->max_moves : 0;
}

// Whether two states have as many pawns and kings on each side.
[[nodiscard]] constexpr auto is_same_balance(auto const& a, auto const& b) noexcept
        -> bool
{
        auto const is_same = [&](auto side) -> bool { return a.num_pieces(side) == b.num_pieces(side) and a.num_pieces(side, king_c) == b.num_pieces(side, king_c); };
        return is_same(black_c) and is_same(white_c);
}

// Whether both sides have one king left, and neither can capture the other's now or is sure to after the next action.
[[nodiscard]] constexpr auto is_lone_kings_draw(draws const& d, auto const& transition, auto const& s)
        -> bool
{
        if (not d.is_lone_kings_draw or s.num_pieces(black_c) != 1 or s.num_pieces(white_c) != 1 or s.num_pieces(black_c, king_c) != 1 or s.num_pieces(white_c, king_c) != 1) {
                return false;
        }
        auto const can_capture = [&](auto const& t) -> bool {
                auto const actions = transition.actions(t);
                return not actions.empty() and actions.front().is_jump();
        };
        return not can_capture(s) and not std::ranges::all_of(transition.actions(s), [&](auto const& a) -> bool { return can_capture(transition.result(s, a)); });
}

} // namespace ludi::dctl::detail

#endif // LUDI_DCTL_DETAIL_GAME_DRAW_HPP
