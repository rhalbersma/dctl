//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_PERFT_HPP
#define LUDI_DCTL_PERFT_HPP

#include <ludi/dctl/detail/action/format.hpp>  // IWYU pragma: keep; formatter
#include <ludi/dctl/detail/perft/report.hpp>   // announce, print_action, report, summary
#include <ludi/dctl/detail/util/stopwatch.hpp> // Stopwatch
#include <ludi/tree/algorithm/perft.hpp>       // perft
#include <algorithm>                           // sort
#include <cstddef>                             // size_t
#include <cstdint>                             // uint64_t
#include <format>                              // format

namespace ludi::dctl {

// Prints the number of leaves at each depth up to a limit, and the time each took.
template<class State>
constexpr auto perft(auto const& transition, State const& state, int depth_limit)
{
        detail::perft::announce(state, depth_limit);
        util::Stopwatch stopwatch;
        stopwatch.start_stop();
        for (auto depth = 1; depth <= depth_limit; ++depth) {
                stopwatch.split_reset();
                auto const nodes = ludi::tree::perft(transition, state, static_cast<std::size_t>(depth));
                stopwatch.split_reset();
                detail::perft::report(depth, nodes, stopwatch);
        }
}

// Prints the number of leaves below each action, in the order of their notation, and returns their sum.
template<class State>
auto divide(auto const& transition, State const& state, int depth)
{
        auto leaf_nodes = std::uint64_t{0};

        auto actions = transition.actions(state);
        std::ranges::sort(actions, [](auto const& lhs, auto const& rhs) {
                return std::format("{:n}", lhs) < std::format("{:n}", rhs);
        });

        detail::perft::announce(state, depth, actions.size());
        util::Stopwatch stopwatch;
        stopwatch.start_stop();
        for (auto index = 1UZ; auto const& action : actions) {
                detail::perft::print_action(index++, action);
                auto const sub_count = ludi::tree::perft(transition, transition.result(state, action), static_cast<std::size_t>(depth - 1));
                leaf_nodes += sub_count;
                stopwatch.split_reset();
                detail::perft::report(depth - 1, sub_count, stopwatch);
        }
        detail::perft::summary(leaf_nodes);
        return leaf_nodes;
}

} // namespace ludi::dctl

#endif // LUDI_DCTL_PERFT_HPP
