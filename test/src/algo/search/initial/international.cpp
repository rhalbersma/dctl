//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <algo/search/fixture.hpp>
#include <ludi/dctl.hpp>
#include <boost/test/unit_test.hpp>

using namespace ludi::dctl::algo;
using namespace ludi::dctl;

using F = search::Fixture<basic_state<variants::international>, search::DefaultObjective>;

BOOST_AUTO_TEST_SUITE(SearchInitialInternational)

BOOST_FIXTURE_TEST_CASE(I, F)
{
        auto const s = basic_state<variants::international>::initial();
        root_.analyze(basic_successor<variants::international>{}, s, 71);
}

BOOST_AUTO_TEST_SUITE_END()
