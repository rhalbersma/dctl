//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_SEARCH_DRAW_HPP
#define LUDI_DCTL_DETAIL_SEARCH_DRAW_HPP

#include <ludi/dctl/detail/game/draw.hpp>   // is_lone_kings_draw, is_reversible, max_endgame_moves
#include <ludi/dctl/detail/game/record.hpp> // record
#include <ludi/tree/node.hpp>               // is_repetition

namespace ludi::dctl::detail::search {

// How far back from a node a predicate holds without a break, and whether that is all the way to the root.
struct streak
{
        int length        = 0;
        bool reaches_root = false;
};

template<class Node>
[[nodiscard]] constexpr auto streak_of(Node const& n, auto pred)
        -> streak
{
        auto result   = streak();
        auto const* m = &n;
        for (; m->parent() and pred(*m); m = m->parent()) {
                ++result.length;
        }
        result.reaches_root = m->parent() == nullptr;
        return result;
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
                auto const by_action = [](auto const& a) -> bool { return is_reversible(a); };
                if (d.max_repetitions != 0 and ludi::tree::is_repetition(n, by_action)) {
                        return true;
                }
                auto const [length, reaches_root] = streak_of(n, [](auto const& m) -> bool { return is_reversible(*m.action()); });
                if (d.max_repetitions != 0 and reaches_root and game.reversible_moves() > 0 and game.count(s) + 1 >= d.max_repetitions) {
                        return true;
                }
                if (d.max_reversible_moves != 0 and length + (reaches_root ? game.reversible_moves() : 0) >= d.max_reversible_moves) {
                        return true;
                }
        }
        if (auto const limit = max_endgame_moves(d, s); limit != 0) {
                auto const [length, reaches_root] = streak_of(n, [&](auto const& m) -> bool { return max_endgame_moves(d, m.parent()->state()) == limit; });
                if (length + (reaches_root ? game.endgame_moves() : 0) >= limit) {
                        return true;
                }
        }
        return is_lone_kings_draw(d, transition, s);
}

} // namespace ludi::dctl::detail::search

#endif // LUDI_DCTL_DETAIL_SEARCH_DRAW_HPP
