//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_PERFT_REPORT_HPP
#define LUDI_DCTL_DETAIL_PERFT_REPORT_HPP

#include <ludi/dctl/detail/action/ostream.hpp> // IWYU pragma: keep; operator<<
#include <ludi/dctl/detail/state/ostream.hpp>  // diag, fen, operator<<
#include <chrono>                              // duration_cast, milliseconds
#include <cstddef>                             // size_t
#include <cstdint>                             // uint64_t
#include <iomanip>                             // setw
#include <iostream>                            // cout, right

namespace ludi::dctl::detail::perft {

void announce(auto const& state, int depth)
{
        std::cout << diag << state;
        std::cout << fen << state << '\n';
        std::cout << "Searching to nominal depth=" << depth << "\n\n";
}

void announce(auto const& state, int depth, std::size_t num_actions)
{
        announce(state, depth);
        std::cout << "Found " << num_actions << " actions, searching each to nominal depth=" << depth - 1 << '\n';
        std::cout << '\n';
}

void print_move(std::size_t index, auto const& action)
{
        std::cout << std::setw(2) << index << "." << action << " ";
}

void report(int depth, std::uint64_t leafs, auto const& stopwatch)
{
        std::cout << "info";

        std::cout << " depth ";
        std::cout << std::setw(2) << depth;

        std::cout << " leafs ";
        constexpr auto leafs_width = 12;
        std::cout << std::setw(leafs_width) << std::right << leafs;

        auto const lap = stopwatch.lap_time();
        std::cout << " time ";
        constexpr auto time_width = 6;
        std::cout << std::setw(time_width) << lap.count();

        auto const knps = static_cast<double>(leafs) / static_cast<double>(std::chrono::duration_cast<std::chrono::milliseconds>(lap).count());
        std::cout << " " << knps << " knps";

        std::cout << '\n';
}

inline void summary(std::uint64_t leafs)
{
        std::cout << "Total leafs: " << leafs << "\n\n";
}

} // namespace ludi::dctl::detail::perft

#endif // LUDI_DCTL_DETAIL_PERFT_REPORT_HPP
