//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <search/fixture.hpp>
#include <ludi/dctl.hpp>
#include <boost/test/unit_test.hpp>
#include <vector>

using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(SearchEGDBfrisian)

using F = search_suite::fixture<basic_state<variants::frisian>>;

// Walinga's book has a win in 41 plies. The state does not yet track the three moves in a row a king may make while its
// side has a pawn, and without that limit the white king wins two plies sooner.
BOOST_FIXTURE_TEST_CASE(Walinga, F)
{
        auto const tests = std::vector<test>{
                {"W:WK46,28:BK43", 39},
        };
        run(tests);
}

BOOST_AUTO_TEST_SUITE_END()
