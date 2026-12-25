//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_SEARCH_HPP
#define LUDI_DCTL_SEARCH_HPP

#include <ludi/dctl/detail/eval/score.hpp>          // score
#include <ludi/dctl/detail/search/objective.hpp>    // IWYU pragma: export; goal, search_objective, terminal_value
#include <ludi/dctl/detail/search/report.hpp>       // announce, print_line, report
#include <ludi/dctl/detail/search/table.hpp>        // cache, state_hash, table_ref
#include <ludi/dctl/detail/util/statistics.hpp>     // Statistics
#include <ludi/dctl/detail/util/stopwatch.hpp>      // Stopwatch
#include <ludi/tree/search/principal_variation.hpp> // principal_variation_search
#include <ludi/tree/search/score.hpp>               // infinity
#include <ludi/tree/search/transposition.hpp>       // bound, transposition
#include <algorithm>                                // find
#include <cassert>                                  // assert
#include <cstddef>                                  // size_t
#include <iterator>                                 // distance
#include <optional>                                 // optional

namespace ludi::dctl {

// Searches states by ever greater depths, and remembers what it found out from one search to the next.
template<class State, search_objective O = search_objective{}>
class search
{
        detail::search::cache m_cache;

public:
        // The score of a state at a depth, after printing the best line at every second depth up to it, from a first one.
        auto analyze(auto const& transition, State const& s, int depth, int first_depth = 1)
                -> int
        {
                auto statistics = Statistics();
                auto pvs        = ludi::tree::principal_variation_search(
                        transition,
                        [](State const& leaf) -> int { return eval::score(leaf); },
                        [&](auto const& n) -> std::optional<int> {
                                statistics.collect(static_cast<int>(n.ply()));
                                return terminal_value<O>(transition, n.state());
                        },
                        detail::search::state_hash<State>(),
                        detail::search::table_ref(&m_cache)
                );

                detail::search::announce(s, depth);
                auto stopwatch = util::Stopwatch();
                stopwatch.start_stop();
                auto value               = 0;
                constexpr auto increment = 2;
                for (auto i = first_depth; i <= depth; i += increment) {
                        statistics.reset();
                        auto const found = pvs(s, i);
                        value            = found.value;
                        stopwatch.split_reset();
                        detail::search::report(i, found, statistics, stopwatch.lap_time(), m_cache);
                        detail::search::print_line(transition, s, found.actions);
                }
                return value;
        }

        // Has the next search try a line's actions first, from a state on. They only order the search, whose score stays its own.
        // Shallower searches would replace them by what they take to be best, so it pays to search at the full depth at once.
        void remember_line(auto const& transition, State s, auto const& line)
        {
                auto const hash = detail::search::state_hash<State>();
                auto table      = detail::search::table_ref(&m_cache);
                for (auto const& action : line) {
                        auto const actions = transition.actions(s);
                        auto const index   = static_cast<std::size_t>(std::ranges::distance(actions.begin(), std::ranges::find(actions, action)));
                        assert(index < actions.size());
                        // At most infinity, by a search of no depth: a bound that holds, and decides nothing.
                        table.insert(hash(s), ludi::tree::transposition(ludi::tree::infinity(), ludi::tree::bound::upper, 0, index));
                        s = transition.result(s, action);
                }
        }

        // A power of two of sets, each of which holds four results.
        void resize_hash(std::size_t num_sets)
        {
                m_cache.resize(num_sets);
        }

        void clear_hash()
        {
                m_cache.clear();
        }
};

} // namespace ludi::dctl

#endif // LUDI_DCTL_SEARCH_HPP
