//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_GAME_DRAW_HPP
#define LUDI_DCTL_DETAIL_GAME_DRAW_HPP

#include <ludi/dctl/detail/game/draws.hpp>  // draws
#include <ludi/dctl/detail/state/color.hpp> // black_c, white_c
#include <ludi/dctl/detail/state/piece.hpp> // king_c
#include <algorithm>                        // all_of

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

// How many moves of both sides together the kind of endgame that a state belongs to may take, or 0 where there is no limit.
[[nodiscard]] constexpr auto max_endgame_moves(draws const& d, auto const& s) noexcept
        -> int
{
        auto const limit_against = [&](auto lone) -> int {
                if (s.num_pieces(lone) != 1 or s.num_pieces(lone, king_c) != 1) {
                        return 0;
                }
                auto const num_pieces = static_cast<int>(s.num_pieces(not lone));
                auto const num_kings  = static_cast<int>(s.num_pieces(not lone, king_c));
                for (auto const& e : d.endgames) {
                        if (num_pieces <= e.num_pieces) {
                                return num_kings >= e.min_kings ? e.max_moves : 0;
                        }
                }
                return 0;
        };
        auto const limit = limit_against(black_c);
        return limit != 0 ? limit : limit_against(white_c);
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
