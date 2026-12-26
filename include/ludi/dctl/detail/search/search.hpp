//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_SEARCH_SEARCH_HPP
#define LUDI_DCTL_DETAIL_SEARCH_SEARCH_HPP

#include <ludi/dctl/detail/eval/score.hpp>            // score
#include <ludi/dctl/detail/game/objective.hpp>        // objective, objectives
#include <ludi/dctl/detail/game/record.hpp>           // record
#include <ludi/dctl/detail/search/draw.hpp>           // is_draw
#include <ludi/dctl/detail/search/iteration.hpp>      // depth_range, iteration
#include <ludi/dctl/detail/search/report.hpp>         // announce, print_line, report
#include <ludi/dctl/detail/search/table.hpp>          // cache, state_hash, table_ref
#include <ludi/dctl/detail/search/terminal_value.hpp> // terminal_value
#include <ludi/dctl/detail/util/statistics.hpp>       // Statistics
#include <ludi/dctl/detail/util/stopwatch.hpp>        // Stopwatch
#include <ludi/tree/search/principal_variation.hpp>   // principal_variation_search
#include <ludi/tree/search/score.hpp>                 // draw_value, infinity
#include <ludi/tree/search/transposition.hpp>         // bound, transposition
#include <boost/accumulators/statistics/max.hpp>      // max
#include <boost/accumulators/statistics/mean.hpp>     // mean
#include <algorithm>                                  // find
#include <cassert>                                    // assert
#include <concepts>                                   // predicate
#include <cstddef>                                    // size_t
#include <iterator>                                   // distance
#include <optional>                                   // optional
#include <type_traits>                                // remove_cvref_t
#include <utility>                                    // as_const, move

namespace ludi::dctl {

// Searches states by ever greater depths, and remembers what it found out from one search to the next.
template<class State, objective O = objectives::standard>
class search
{
        detail::search::cache m_cache;

public:
        // Searches the present state of a game, with an eye to the draws that it ends in.
        auto deepen(auto const& transition, record<State> const& game, depth_range depths, std::predicate<std::size_t> auto stop, auto on_iteration)
        {
                return deepen(transition, game.state(), depths, stop, on_iteration, [&](auto const& n) -> bool { return detail::search::is_draw(transition, game, n); });
        }

        // Searches a state on its own, where only the objective ends play, however long it takes.
        auto deepen(auto const& transition, State const& s, depth_range depths, std::predicate<std::size_t> auto stop, auto on_iteration)
        {
                return deepen(transition, s, depths, stop, on_iteration, [](auto const&) -> bool { return false; });
        }

private:
        // Searches a state to one depth after another. After each, on_iteration takes what was found, and says whether to go
        // on. Every few nodes stop takes the number of nodes so far, and says whether to give up the depth now searched, whose
        // result is lost. It is not asked during the first depth, so that there is always a result, which is returned: the
        // last one that was completed.
        auto deepen(auto const& transition, State const& s, depth_range depths, std::predicate<std::size_t> auto stop, auto on_iteration, auto is_draw)
                -> iteration<typename std::remove_cvref_t<decltype(transition)>::action_type>
        {
                class stopped
                {};

                using action_type = std::remove_cvref_t<decltype(transition)>::action_type;

                constexpr auto nodes_per_poll = 1024UZ;

                auto statistics = Statistics();
                auto visited    = 0UZ;
                auto can_stop   = false;
                auto pvs        = ludi::tree::principal_variation_search(
                        transition,
                        [](State const& leaf) -> int { return eval::score<O>(leaf); },
                        [&](auto const& n) -> std::optional<int> {
                                // An exception is what leaves a recursion as deep as this one, and it leaves the table as it is.
                                ++visited;
                                if (visited % nodes_per_poll == 0 and can_stop and stop(visited)) {
                                        throw stopped();
                                }
                                statistics.collect(static_cast<int>(n.ply()));
                                if (auto const value = terminal_value<O>(transition, n.state()); value or not is_draw(n)) {
                                        return value;
                                }
                                return ludi::tree::draw_value();
                        },
                        detail::search::state_hash<State>(),
                        detail::search::table_ref(&m_cache)
                );

                auto stopwatch = util::Stopwatch();
                stopwatch.start_stop();
                auto result = iteration<action_type>();
                try {
                        for (auto depth = depths.first; depth <= depths.last; depth += depths.step) {
                                statistics.reset();
                                auto found = pvs(s, depth);
                                stopwatch.split_reset();
                                result = {
                                        .depth       = depth,
                                        .mean_depth  = boost::accumulators::mean(statistics.ply()),
                                        .max_depth   = boost::accumulators::max(statistics.ply()),
                                        .value       = found.value,
                                        .actions     = std::move(found.actions),
                                        .nodes       = found.nodes,
                                        .time        = stopwatch.lap_time(),
                                        .total_nodes = result.total_nodes + found.nodes,
                                        .total_time  = stopwatch.elapsed_time()
                                };
                                if (not on_iteration(std::as_const(result)) or stop(visited)) {
                                        break;
                                }
                                can_stop = true;
                        }
                } catch (stopped const&) { // NOLINT(bugprone-empty-catch): the last completed depth is the result
                }
                return result;
        }

public:
        // The score of a state at a depth, after printing the best line at every second depth up to it, from a first one.
        auto analyze(auto const& transition, State const& s, int depth, int first_depth = 1)
                -> int
        {
                detail::search::announce(s, depth);
                auto const found = deepen(
                        transition, s, {.first = first_depth, .last = depth, .step = 2},
                        [](std::size_t) -> bool { return false; },
                        [&](auto const& i) -> bool {
                                detail::search::report(i, m_cache);
                                detail::search::print_line(transition, s, i.actions);
                                return true;
                        }
                );
                return found.value;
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

#endif // LUDI_DCTL_DETAIL_SEARCH_SEARCH_HPP
