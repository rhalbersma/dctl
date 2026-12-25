//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_SEARCH_ITERATION_HPP
#define LUDI_DCTL_DETAIL_SEARCH_ITERATION_HPP

#include <chrono>  // milliseconds
#include <cstddef> // size_t
#include <vector>  // vector

namespace ludi::dctl {

// The nominal depths that a search goes through.
struct depth_range
{
        int first = 1;
        int last  = 1;
        int step  = 1;
};

// What a search found at one depth. The totals are over all depths so far.
template<class Action>
struct iteration
{
        int depth         = 0;
        double mean_depth = 0;
        double max_depth  = 0;
        int value         = 0;
        std::vector<Action> actions;
        std::size_t nodes = 0;
        std::chrono::milliseconds time{};
        std::size_t total_nodes = 0;
        std::chrono::milliseconds total_time{};
};

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_SEARCH_ITERATION_HPP
