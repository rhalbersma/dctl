//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_SEARCH_DRAW_HPP
#define LUDI_DCTL_DETAIL_SEARCH_DRAW_HPP

#include <ludi/dctl/detail/game/draw.hpp>   // find_endgame, is_lone_kings_draw, is_reversible, min_repetition_moves, repetition_moves_step
#include <ludi/dctl/detail/game/record.hpp> // record

namespace ludi::dctl::detail::search {

// Whether the kind of endgame that a node is in has lasted for as many moves as it may, those of the game before the root included.
template<class State>
[[nodiscard]] constexpr auto is_endgame_draw(record<State> const& game, auto const& n)
        -> bool
{
        auto const& d          = game.draws();
        auto const* const kind = find_endgame(d, n.state());
        if (kind == nullptr) {
                return false;
        }
        auto length   = 0;
        auto const* m = &n;
        for (; m->parent() and find_endgame(d, m->parent()->state()) == kind; m = m->parent()) {
                ++length;
        }
        return length + (m->parent() ? 0 : game.endgame_moves()) >= kind->max_moves;
}

// Whether a node below the root of a search is drawn, given the game up to that root. A state that occurs twice on the way
// from the root counts as a draw at once: what a side can do once, it can do again. One from before the root has to occur as
// often as in the game itself.
template<class State>
[[nodiscard]] constexpr auto is_draw(auto const& transition, record<State> const& game, auto const& n)
        -> bool
{
        if (n.parent() == nullptr) {
                return false;
        }
        auto const& d = game.draws();
        auto const& s = n.state();
        if (is_reversible(*n.action())) {
                auto length   = 0;
                auto const* m = &n;
                for (; m->parent() and is_reversible(*m->action()); m = m->parent()) {
                        ++length;
                        if (d.max_repetitions != 0 and length >= min_repetition_moves and length % repetition_moves_step == 0 and m->parent()->hash() == n.hash()) {
                                return true;
                        }
                }
                if (m->parent() == nullptr) {
                        if (d.max_repetitions != 0 and 1 + game.count_before(s, length) >= d.max_repetitions) {
                                return true;
                        }
                        length += game.reversible_moves();
                }
                if (d.max_reversible_moves != 0 and length >= d.max_reversible_moves) {
                        return true;
                }
        }
        return is_endgame_draw(game, n) or is_lone_kings_draw(d, transition, s);
}

} // namespace ludi::dctl::detail::search

#endif // LUDI_DCTL_DETAIL_SEARCH_DRAW_HPP
