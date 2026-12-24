//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <search/fixture.hpp>
#include <ludi/dctl.hpp>
#include <boost/test/unit_test.hpp>

using namespace ludi::dctl;

using F = search_suite::fixture<basic_state<variants::international>>;

namespace {

BOOST_AUTO_TEST_SUITE(SearchInitialInternational)

BOOST_FIXTURE_TEST_CASE(I, F)
{
        auto const s         = basic_state<variants::international>::initial();
        constexpr auto plies = 15;
        m_search.analyze(basic_successor<variants::international>{}, s, plies);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
