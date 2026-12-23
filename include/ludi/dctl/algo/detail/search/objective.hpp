//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_ALGO_DETAIL_SEARCH_OBJECTIVE_HPP
#define LUDI_DCTL_ALGO_DETAIL_SEARCH_OBJECTIVE_HPP

#include <ludi/dctl/algo/detail/search/score.hpp> // draw_value, infinity, loss_min, win_min
#include <cstdint>                                // uint8_t
#include <iterator>                               // ssize

namespace ludi::dctl::algo::search {

// What ends a game.
enum class goal : std::uint8_t
{
        no_actions_left, // the first side to run out of moves loses
        kingscourt,      // the first side to get a king wins
};

// How a repeated position scores.
enum class cycle_scoring : std::uint8_t
{
        heuristic_draw,
        first_player_win,
        second_player_win,
};

// The aim of a game: what ends it, whether its loser wins, and how a repetition scores.
struct objective
{
        search::goal goal   = goal::no_actions_left;
        bool is_misere      = false;
        cycle_scoring cycle = cycle_scoring::heuristic_draw;

        [[nodiscard]] friend auto operator==(objective const&, objective const&) -> bool = default;
};

template<class State>
auto is_cycle(State const& /*p*/) -> bool
{ /*

         // a cycle needs at least 4 reversible moves
         if (p.reversible_actions() < 4) return false;

         // find the parent position at 4 ply above the current position
         auto q = grand_parent(*grand_parent(p));

         // compare the ancestor hash indices with the current hash index
         for (auto i = 4; i <= p.reversible_actions(); i += 2) {
                 if (q->hash() == p.hash())
                         return true;
                 q = grand_parent(*q);
         }*/
        return false;
}

template<class State>
auto is_no_progress(State const& s [[maybe_unused]]) -> bool
{
        return false;
}

template<class State>
auto is_draw(State const& s) -> bool
{
        return is_cycle(s) or is_no_progress(s);
}

// The objective's scoring of the positions that end a search.
template<objective O>
struct basic_objective
{
        static constexpr auto spec = O;

        template<class State, class Transition>
        [[nodiscard]] static auto is_terminal(State const& s, Transition transition) -> bool
        {
                if constexpr (O.goal == goal::kingscourt) {
                        if (std::ssize(active_kings(s)) - std::ssize(passive_kings(s)) < 0) {
                                return true;
                        }
                }
                return transition.empty(s);
        }

        [[nodiscard]] static auto terminal_value() -> int
        {
                return O.is_misere ? -loss_min() : loss_min();
        }

        template<class State>
        [[nodiscard]] static auto cycle_value(State const& /*s*/) -> int
        {
                if constexpr (O.cycle == cycle_scoring::heuristic_draw) {
                        return draw_value();
                } else if constexpr (O.cycle == cycle_scoring::first_player_win) {
                        return win_min();
                } else {
                        return -win_min();
                }
        }

        template<class State, class Transition>
        [[nodiscard]] static auto value(State const& s, Transition transition) -> int
        {
                if (is_cycle(s)) {
                        return cycle_value(s);
                }

                if (is_terminal(s, transition)) {
                        return terminal_value();
                }

                return -infinity();
        }
};

} // namespace ludi::dctl::algo::search

#endif // LUDI_DCTL_ALGO_DETAIL_SEARCH_OBJECTIVE_HPP
