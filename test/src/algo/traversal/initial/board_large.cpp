//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <variants.hpp> // test_variants
#include <algo/traversal/fixture.hpp>
#include <ludi/dctl.hpp>
#include <boost/test/unit_test.hpp>
#include <cstddef> // size_t
#include <vector>

using namespace ludi::dctl::algo;
using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(TraversalInitialLarge)

BOOST_AUTO_TEST_CASE(Board12x12)
{
        // The "Perft on large boards" thread on the FMJD forum (results until depth=10)
        // http://damforum.nl/bb3/viewtopic.php?f=53&t=4563&start=3

        auto const leafs = std::vector<std::size_t>{11, 121, 1'222, 10'053, 79'049, 584'100, 4'369'366, 31'839'056, 237'209'258, 1'761'652'936};

        {
                auto const state = basic_state<variants::canadian>::initial();
                traversal::test(basic_successor<variants::canadian>{}, state, leafs);
        }

        {
                auto const state = basic_state<variants::sri_lankan>::initial();
                traversal::test(basic_successor<variants::sri_lankan>{}, state, leafs);
        }
}

BOOST_AUTO_TEST_CASE(Board14x14)
{
        // The "Perft on large boards" thread on the FMJD forum (results until depth=9)
        // http://damforum.nl/bb3/viewtopic.php?f=53&t=4563&start=5

        auto const state = basic_state<test_variants::international_14x14>::initial();
        auto const leafs = std::vector<std::size_t>{13, 169, 2'042, 20'513, 195'333, 1'710'812, 15'007'858, 127'249'292, 1'093'968'733};

        traversal::test(basic_successor<test_variants::international_14x14>{}, state, leafs);
}

BOOST_AUTO_TEST_SUITE_END()
