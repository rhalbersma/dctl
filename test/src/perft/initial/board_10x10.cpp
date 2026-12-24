//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <perft/fixture.hpp>
#include <ludi/dctl.hpp>
#include <boost/test/unit_test.hpp>
#include <cstdint> // uint64_t
#include <vector>

using namespace ludi::dctl;

namespace {

BOOST_AUTO_TEST_SUITE(PerftInitialBoard10x10)

// The "Standard validation generator moves" thread on the shashki forum
// http://shashki.com/PNphpBB2-viewtopic-t-627-start-69.html

// The "Perft" thread on the FMJD forum (results until depth=11)
// http://damforum.nl/bb3/viewtopic.php?f=53&t=2308&start=4

BOOST_AUTO_TEST_CASE(International)
{
        auto const state = basic_state<variants::international>::initial();
        auto const leafs = std::vector<std::vector<std::uint64_t>>{
                {9, 81, 658, 4'265, 27'117, 167'140, 1'049'442, 6'483'971, 41'022'614, 258'935'682, 1'666'207'133, 10'752'899'471},
                {9, 81, 658, 4'265, 27'117, 167'140, 1'049'442, 6'483'961, 41'022'423, 258'895'763, 1'665'861'398}
        };
        perft_suite::check(basic_successor<variants::international, keep_duplicates_tag>{}, state, leafs[0]);
        perft_suite::check(basic_successor<variants::international, drop_duplicates_tag>{}, state, leafs[1]);
}

BOOST_AUTO_TEST_CASE(Killer)
{
        auto const state = basic_state<variants::killer>::initial();
        auto const leafs = std::vector<std::vector<std::uint64_t>>{
                {9, 81, 658, 4'265, 27'117, 167'140, 1'049'442, 6'483'971, 41'022'614, 258'935'682, 1'666'207'133, 10'752'899'471},
                {9, 81, 658, 4'265, 27'117, 167'140, 1'049'442, 6'483'961, 41'022'423, 258'895'763, 1'665'861'398}
        };
        perft_suite::check(basic_successor<variants::killer, keep_duplicates_tag>{}, state, leafs[0]);
        perft_suite::check(basic_successor<variants::killer, drop_duplicates_tag>{}, state, leafs[1]);
}

// http://damforum.nl/bb3/viewtopic.php?f=53&t=2822&start=15

BOOST_AUTO_TEST_CASE(Frisian)
{
        auto const state = basic_state<variants::frisian>::initial();
        auto const leafs = std::vector<std::vector<std::uint64_t>>{
                {9, 81, 658, 3'880, 21'345, 103'584, 550'314, 2'907'905, 16'204'497, 90'161'025, 521'287'205},
                {9, 81, 658, 3'874, 21'265, 102'431, 540'126, 2'825'779, 15'605'069, 85'817'725, 491'186'430}
        };
        perft_suite::check(basic_successor<variants::frisian, keep_duplicates_tag>{}, state, leafs[0]);
        perft_suite::check(basic_successor<variants::frisian, drop_duplicates_tag>{}, state, leafs[1]);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
