//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_PERFT_REPORT_HPP
#define LUDI_DCTL_DETAIL_PERFT_REPORT_HPP

#include <ludi/dctl/detail/action/format.hpp> // IWYU pragma: keep; formatter
#include <ludi/dctl/detail/state/format.hpp>  // IWYU pragma: keep; formatter
#include <chrono>                             // duration_cast, milliseconds
#include <cstddef>                            // size_t
#include <cstdint>                            // uint64_t
#include <print>                              // print, println

namespace ludi::dctl::detail::perft {

void announce(auto const& state, int depth)
{
        std::print("{0}{0:f}\nSearching to nominal depth={1}\n\n", state, depth);
}

void announce(auto const& state, int depth, std::size_t num_actions)
{
        announce(state, depth);
        std::print("Found {} actions, searching each to nominal depth={}\n\n", num_actions, depth - 1);
}

void print_action(std::size_t index, auto const& action)
{
        std::print("{:2}.{} ", index, action);
}

void report(int depth, std::uint64_t leafs, auto const& stopwatch)
{
        auto const time = std::chrono::duration_cast<std::chrono::milliseconds>(stopwatch.lap_time()).count();
        auto const knps = static_cast<double>(leafs) / static_cast<double>(time);
        std::println("info depth {:2} leafs {:12} time {:6} {:g} knps", depth, leafs, time, knps);
}

inline void summary(std::uint64_t leafs)
{
        std::print("Total leafs: {}\n\n", leafs);
}

} // namespace ludi::dctl::detail::perft

#endif // LUDI_DCTL_DETAIL_PERFT_REPORT_HPP
