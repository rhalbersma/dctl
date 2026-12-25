//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_SEARCH_REPORT_HPP
#define LUDI_DCTL_DETAIL_SEARCH_REPORT_HPP

#include <ludi/dctl/detail/action/format.hpp>     // IWYU pragma: keep; formatter
#include <ludi/dctl/detail/state/format.hpp>      // IWYU pragma: keep; formatter
#include <ludi/dctl/detail/util/statistics.hpp>   // Statistics
#include <ludi/tree/search/score.hpp>             // is_loss, is_win, loss_ply, win_ply
#include <boost/accumulators/statistics/max.hpp>  // max
#include <boost/accumulators/statistics/mean.hpp> // mean
#include <chrono>                                 // duration, milliseconds
#include <print>                                  // print, println
#include <string>                                 // string, to_string

namespace ludi::dctl::detail::search {

// A loss or a win by its plies, such as L4 or W3, and any other score as a number.
[[nodiscard]] inline auto score_text(int value)
        -> std::string
{
        if (ludi::tree::is_loss(value)) {
                return "L" + std::to_string(ludi::tree::loss_ply(value));
        }
        if (ludi::tree::is_win(value)) {
                return "W" + std::to_string(ludi::tree::win_ply(value));
        }
        return std::to_string(value);
}

void announce(auto const& state, int depth)
{
        std::print("{0}{0:f}\nSearching to nominal depth={1}\n\n", state, depth);
}

// The score, the nominal, mean and greatest depth, the nodes and their number per second, and the table's use in permille.
void report(int depth, auto const& found, Statistics const& statistics, std::chrono::milliseconds time, auto const& table)
{
        constexpr auto permille = 1000.0;

        auto const nps      = static_cast<double>(found.nodes) / std::chrono::duration<double>(time).count();
        auto const hashfull = permille * static_cast<double>(table.size()) / static_cast<double>(table.capacity());
        std::println(
                "info score {:>3} depth {:2}/{:.1f}/{:.0f} nodes {:11} time {:6} nps {:7.0f} hashfull {:4.0f}",
                score_text(found.value), depth, boost::accumulators::mean(statistics.ply()), boost::accumulators::max(statistics.ply()), found.nodes, time.count(), nps, hashfull
        );
}

// The best line, with a number before each move of the side that began, and the state it leads to.
template<class State>
void print_line(auto const& transition, State s, auto const& actions)
{
        constexpr auto plies_per_line = 10UZ;
        for (auto ply = 0UZ; auto const& a : actions) {
                if (ply % 2 == 0) {
                        std::print("{:2}. ", (ply / 2) + 1);
                }
                ++ply;
                std::print("{}{}", a, ply % plies_per_line == 0 ? '\n' : ' ');
                s = transition.result(s, a);
        }
        std::print("\n{}", s);
}

} // namespace ludi::dctl::detail::search

#endif // LUDI_DCTL_DETAIL_SEARCH_REPORT_HPP
