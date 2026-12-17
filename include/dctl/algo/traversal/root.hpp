//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_ALGO_TRAVERSAL_ROOT_HPP
#define DCTL_ALGO_TRAVERSAL_ROOT_HPP

#include <dctl/action.hpp>
#include <dctl/board.hpp>
#include <dctl/game.hpp>
#include <dctl/rules.hpp>
#include <dctl/state.hpp>
#include <dctl/transition.hpp>
#include <dctl/util/stopwatch.hpp>
#include <dctl/variant.hpp>
#include <tabula/game/perft.hpp> // perft
#include <algorithm>             // sort
#include <chrono>                // milliseconds
#include <cstddef>
#include <iomanip>
#include <iostream>

namespace dctl::algo::traversal {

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

void report(int depth, std::size_t leafs, auto const& stopwatch)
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

        /*
                double const hashfull = 1000 * (static_cast<double>(e.handle_->TT_.size()) / static_cast<double>(e.handle_->TT_.capacity()));
                std::cout << " hashfull ";
                std::cout << std::setw( 4) << std::right << hashfull;
        */
        std::cout << '\n';
}

inline void summary(std::size_t leafs)
{
        std::cout << "Total leafs: " << leafs << "\n\n";
}

template<class State>
constexpr auto perft(auto const& transition, State const& state, int depth_limit)
{
        announce(state, depth_limit);
        util::Stopwatch stopwatch;
        stopwatch.start_stop();
        for (auto depth = 1; depth <= depth_limit; ++depth) {
                stopwatch.split_reset();
                auto const nodes = tabula::perft(transition, state, static_cast<std::size_t>(depth));
                stopwatch.split_reset();
                report(depth, nodes, stopwatch);
        }
}

template<class State>
auto divide(auto const& transition, State const& state, int depth)
{
        auto leaf_nodes = 0UZ;

        auto actions = transition.generate(state);
        std::ranges::sort(actions, [](auto const& lhs, auto const& rhs) {
                return str_numeric(lhs) < str_numeric(rhs);
        });

        announce(state, depth, actions.size());
        util::Stopwatch stopwatch;
        stopwatch.start_stop();
        for (auto index = 1UZ; auto const& action : actions) {
                print_move(index++, action);
                auto const sub_count = tabula::perft(transition, transition.apply(state, action), static_cast<std::size_t>(depth - 1));
                leaf_nodes += sub_count;
                stopwatch.split_reset();
                report(depth - 1, sub_count, stopwatch);
        }
        summary(leaf_nodes);
        return leaf_nodes;
}

} // namespace dctl::algo::traversal

#endif // DCTL_ALGO_TRAVERSAL_ROOT_HPP
