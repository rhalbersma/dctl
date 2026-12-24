//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_SEARCH_REPORT_HPP
#define LUDI_DCTL_DETAIL_SEARCH_REPORT_HPP

#include <ludi/dctl/detail/action/ostream.hpp>    // IWYU pragma: keep; operator<<
#include <ludi/dctl/detail/state/ostream.hpp>     // diag, fen, operator<<
#include <ludi/dctl/detail/util/statistics.hpp>   // Statistics
#include <ludi/tree/search/score.hpp>             // is_loss, is_win, loss_ply, win_ply
#include <boost/accumulators/statistics/max.hpp>  // max
#include <boost/accumulators/statistics/mean.hpp> // mean
#include <chrono>                                 // duration, milliseconds
#include <iomanip>                                // setprecision, setw
#include <iostream>                               // cout, fixed, right
#include <string>                                 // string, to_string

namespace ludi::dctl::detail::search {

// A loss or a win by its plies, such as L4 or W3, and any other score as a number.
[[nodiscard]] inline auto print(int value)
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
        std::cout << diag << state;
        std::cout << fen << state << '\n';
        std::cout << "Searching to nominal depth=" << depth << "\n\n";
}

// The score, the nominal, mean and greatest depth, the nodes and their number per second, and the table's use in permille.
void report(int depth, auto const& found, Statistics const& statistics, std::chrono::milliseconds time, auto const& table)
{
        constexpr auto score_width = 3;
        constexpr auto depth_width = 2;
        constexpr auto nodes_width = 11;
        constexpr auto time_width  = 6;
        constexpr auto nps_width   = 7;
        constexpr auto full_width  = 4;
        constexpr auto permille    = 1000.0;

        auto const nps      = static_cast<double>(found.nodes) / std::chrono::duration<double>(time).count();
        auto const hashfull = permille * static_cast<double>(table.size()) / static_cast<double>(table.capacity());
        std::cout << "info score " << std::setw(score_width) << std::right << print(found.value)
                  << " depth " << std::setw(depth_width) << depth
                  << std::fixed << std::setprecision(1) << "/" << boost::accumulators::mean(statistics.ply())
                  << std::setprecision(0) << "/" << boost::accumulators::max(statistics.ply())
                  << " nodes " << std::setw(nodes_width) << found.nodes
                  << " time " << std::setw(time_width) << time.count()
                  << " nps " << std::setw(nps_width) << nps
                  << " hashfull " << std::setw(full_width) << hashfull << '\n';
}

// The best line, with a number before each move of the side that began, and the state it leads to.
template<class State>
void print_line(auto const& transition, State s, auto const& actions)
{
        constexpr auto plies_per_line = 10UZ;
        for (auto ply = 0UZ; auto const& a : actions) {
                if (ply % 2 == 0) {
                        std::cout << std::setw(2) << std::right << (ply / 2) + 1 << ". ";
                }
                ++ply;
                std::cout << a << (ply % plies_per_line == 0 ? '\n' : ' ');
                s = transition.result(s, a);
        }
        std::cout << '\n'
                  << diag << s;
}

} // namespace ludi::dctl::detail::search

#endif // LUDI_DCTL_DETAIL_SEARCH_REPORT_HPP
