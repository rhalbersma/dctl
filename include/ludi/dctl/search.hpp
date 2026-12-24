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
#include <cstddef>                                  // size_t
#include <optional>                                 // optional

namespace ludi::dctl {

// Searches states by ever greater depths, and remembers what it found out from one search to the next.
template<class State, search_objective O = search_objective{}>
class search
{
        detail::search::cache m_cache;

public:
        // The score of a state at a depth, after printing the best line at every second depth up to it.
        auto analyze(auto const& transition, State const& s, int depth)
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
                for (auto i = 1; i <= depth; i += increment) {
                        statistics.reset();
                        auto const found = pvs(s, i);
                        value            = found.value;
                        stopwatch.split_reset();
                        detail::search::report(i, found, statistics, stopwatch.lap_time(), m_cache);
                        detail::search::print_line(transition, s, found.actions);
                }
                return value;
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
