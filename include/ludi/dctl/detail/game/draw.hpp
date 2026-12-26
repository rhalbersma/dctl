//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_GAME_DRAW_HPP
#define LUDI_DCTL_DETAIL_GAME_DRAW_HPP

#include <ludi/dctl/detail/board/mask.hpp>  // basic_mask
#include <ludi/dctl/detail/game/draws.hpp>  // draws, endgame
#include <ludi/dctl/detail/state/color.hpp> // black_c, white_c
#include <ludi/dctl/detail/state/piece.hpp> // king_c
#include <algorithm>                        // all_of, find_if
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

// The kind of endgame with a limit that a state belongs to, or nullptr where there is none.
[[nodiscard]] constexpr auto find_endgame(draws const& d, auto const& s) noexcept
        -> endgame const*
{
        using mask_type = basic_mask<typename std::remove_cvref_t<decltype(s)>::board_type>;

        auto const endgame_against = [&](auto lone) -> endgame const* {
                if (s.num_pieces(lone) != 1 or s.num_pieces(lone, king_c) != 1) {
                        return nullptr;
                }
                auto const num_pieces = static_cast<int>(s.num_pieces(not lone));
                auto const num_kings  = static_cast<int>(s.num_pieces(not lone, king_c));
                auto const* const e   = std::ranges::find_if(d.endgames, [&](auto const& x) -> bool { return num_pieces <= x.num_pieces; });
                if (e == d.endgames.end() or num_kings < e->min_kings) {
                        return nullptr;
                }
                return not e->is_on_main_diagonal or (s.pieces(lone, king_c) - mask_type::main_diagonal).empty() ? e : nullptr;
        };
        auto const* const e = endgame_against(black_c);
        return e != nullptr ? e : endgame_against(white_c);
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
