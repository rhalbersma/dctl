//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <variants.hpp> // test_variants
#include <perft/fixture.hpp>
#include <ludi/dctl.hpp>
#include <boost/test/unit_test.hpp>
#include <cstdint> // uint64_t
#include <vector>

using namespace ludi::dctl;

namespace {

BOOST_AUTO_TEST_SUITE(PerftInitialBoardRectangular)

BOOST_AUTO_TEST_CASE(Spantsiretti)
{
        auto const state = basic_state<test_variants::spantsiretti>::initial();
        auto const leafs = std::vector<std::uint64_t>{9, 81, 658, 4'265, 27'117, 167'140, 1'029'319, 6'127'190, 36'751'086, 218'398'167, 1'306'818'894};
        perft_suite::check(basic_successor<test_variants::spantsiretti>{}, state, leafs);
}

BOOST_AUTO_TEST_CASE(Ktar08x10)
{
        auto const state = basic_state<test_variants::ktar_08x10>::initial();
        auto const leafs = std::vector<std::uint64_t>{7, 49, 302, 1'469, 7'473, 37'628, 193'605, 995'303, 5'222'464, 27'405'228, 146'853'805};
        perft_suite::check(basic_successor<test_variants::ktar_08x10>{}, state, leafs);
}

BOOST_AUTO_TEST_CASE(Ktar10x11)
{
        auto const state = basic_state<test_variants::ktar_10x11>::initial();
        auto const leafs = std::vector<std::uint64_t>{9, 81, 810, 7'583, 74'602, 688'835, 6'555'302, 59'796'721, 558'094'366, 5'058'805'542};
        perft_suite::check(basic_successor<test_variants::ktar_10x11>{}, state, leafs);
}

// The "Perft on rectangular boards" thread on the FMJD forum (results until depth=9)
// http://damforum.nl/bb3/viewtopic.php?f=53&t=3014

// The "Perft on large boards" thread on the FMJD forum (results until depth=11)
// http://damforum.nl/bb3/viewtopic.php?f=53&t=4563&start=2

BOOST_AUTO_TEST_CASE(Ktar10x12)
{
        auto const state = basic_state<test_variants::ktar_10x12>::initial();
        auto const leafs = std::vector<std::uint64_t>{9, 81, 658, 4'265, 27'117, 167'140, 1'049'442, 6'483'961, 41'291'394, 263'895'730, 1'731'541'289};
        perft_suite::check(basic_successor<test_variants::ktar_10x12>{}, state, leafs);
}

// The "Perft on large boards" thread on the FMJD forum (results until depth=10)
// http://damforum.nl/bb3/viewtopic.php?f=53&t=4563&start=1

BOOST_AUTO_TEST_CASE(Board12x10)
{
        auto const state = basic_state<test_variants::international_12x10>::initial();
        auto const leafs = std::vector<std::uint64_t>{11, 121, 1'222, 10'053, 79'049, 584'100, 4'369'366, 31'839'056, 236'364'607, 1'742'748'504};
        perft_suite::check(basic_successor<test_variants::international_12x10>{}, state, leafs);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
