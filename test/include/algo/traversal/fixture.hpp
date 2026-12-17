//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef ALGO_TRAVERSAL_FIXTURE_HPP
#define ALGO_TRAVERSAL_FIXTURE_HPP

#include <dctl/core/model/basic_transition.hpp> // transition_for
#include <tabula/game/perft.hpp>                // perft
#include <boost/test/unit_test.hpp>             // BOOST_CHECK_EQUAL
#include <cstddef>                              // size_t

namespace dctl::algo::traversal {

template<class State>
void test(State const& state, auto const& node_counts, auto const& model)
{
        auto const transition = core::transition_for<State>(model);
        for (auto depth = 1UZ; auto const& node_count : node_counts) {
                BOOST_CHECK_EQUAL(node_count, tabula::perft(transition, state, depth++));
        }
}

} // namespace dctl::algo::traversal

#endif // ALGO_TRAVERSAL_FIXTURE_HPP
