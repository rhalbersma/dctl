//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef ALGO_TRAVERSAL_FIXTURE_HPP
#define ALGO_TRAVERSAL_FIXTURE_HPP

#include <ludi/tree/algorithm/perft.hpp> // perft
#include <boost/test/unit_test.hpp>      // BOOST_CHECK_EQUAL

namespace ludi::dctl::algo::traversal {

// The node counts at successive depths, from first_depth on.
template<class State>
void test(auto const& transition, State const& state, auto const& node_counts, std::size_t first_depth = 1)
{
        for (auto depth = first_depth; auto const& node_count : node_counts) {
                BOOST_CHECK_EQUAL(node_count, ludi::tree::perft(transition, state, depth++));
        }
}

} // namespace ludi::dctl::algo::traversal

#endif // ALGO_TRAVERSAL_FIXTURE_HPP
