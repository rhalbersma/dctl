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

BOOST_AUTO_TEST_SUITE(PerftInitialBoard08x08)

BOOST_AUTO_TEST_CASE(Brazilian)
{
        // The "Standard validation generator moves" thread on the shashki forum
        // http://shashki.com/PNphpBB2-viewtopic-t-627-start-78.html

        auto const state = basic_state<variants::brazilian>::initial();
        auto const leafs = std::vector<std::vector<std::uint64_t>>{
                {7, 49, 302, 1'469, 7'473, 37'628, 187'302, 907'836, 4'431'847, 21'566'606, 105'534'946, 512'171'742, 2'483'592'238},
                {7, 49, 302, 1'469, 7'473, 37'628, 187'302, 907'830, 4'431'766, 21'560'022, 105'491'257, 511'882'477, 2'481'546'396}
        };
        perft_suite::check(basic_successor<variants::brazilian, keep_duplicates_tag>{}, state, leafs[0]);
        perft_suite::check(basic_successor<variants::brazilian, drop_duplicates_tag>{}, state, leafs[1]);
}

BOOST_AUTO_TEST_CASE(Pool)
{
        // The "Standard validation generator moves" thread on the shashki forum
        // http://shashki.com/PNphpBB2-viewtopic-t-627-start-57.html

        auto const state = basic_state<variants::pool>::initial();
        auto const leafs = std::vector<std::vector<std::uint64_t>>{
                {7, 49, 302, 1'469, 7'482, 37'986, 190'146, 929'902, 4'570'615, 22'442'551, 110'877'932, 544'300'084, 2'670'481'140},
                {7, 49, 302, 1'469, 7'482, 37'986, 190'146, 929'896, 4'570'534, 22'435'955, 110'833'952, 544'005'148, 2'668'385'616}
        };
        perft_suite::check(basic_successor<variants::pool, keep_duplicates_tag>{}, state, leafs[0]);
        perft_suite::check(basic_successor<variants::pool, drop_duplicates_tag>{}, state, leafs[1]);
}

BOOST_AUTO_TEST_CASE(Russian)
{
        // The "Standard validation generator moves" thread on the shashki forum
        // http://shashki.com/PNphpBB2-viewtopic-t-627-start-126.html

        auto const state = basic_state<variants::russian>::initial();
        auto const leafs = std::vector<std::vector<std::uint64_t>>{
                {7, 49, 302, 1'469, 7'482, 37'986, 190'146, 929'905, 4'570'667, 22'450'628, 110'961'169, 545'059'387, 2'675'994'747, 13'138'899'366},
                {7, 49, 302, 1'469, 7'482, 37'986, 190'146, 929'899, 4'570'586, 22'444'032, 110'917'189, 544'770'444, 2'673'979'569}
        };
        perft_suite::check(basic_successor<variants::russian, keep_duplicates_tag>{}, state, leafs[0]);
        perft_suite::check(basic_successor<variants::russian, drop_duplicates_tag>{}, state, leafs[1]);
}

BOOST_AUTO_TEST_CASE(Checkers)
{
        // The "Standard validation generator moves" thread on the shashki forum
        // http://shashki.com/PNphpBB2-viewtopic-t-627-start-126.html

        auto const state = basic_state<variants::checkers>::initial();
        auto const leafs = std::vector<std::vector<std::uint64_t>>{
                {7, 49, 302, 1'469, 7'361, 36'768, 179'740, 845'931, 3'963'680, 18'391'564, 85'242'128, 388'623'673, 1'766'623'630, 7'978'439'499},
                {7, 49, 302, 1'469, 7'361, 36'768, 179'740, 845'931, 3'963'680, 18'391'564, 85'242'128, 388'617'999, 1'766'564'893}
        };
        perft_suite::check(basic_successor<variants::checkers, keep_duplicates_tag>{}, state, leafs[0]);
        perft_suite::check(basic_successor<variants::checkers, drop_duplicates_tag>{}, state, leafs[1]);
}

BOOST_AUTO_TEST_CASE(Czech)
{
        // The "Perft for all recognized draughts variants thread" on the FMJD forum
        // http://damforum.nl/bb3/viewtopic.php?f=53&t=2822

        auto const state = basic_state<variants::czech>::initial();
        auto const leafs = std::vector<std::vector<std::uint64_t>>{
                {7, 49, 302, 1'469, 7'361, 36'768, 179'740, 845'931, 3'963'671, 18'368'918, 84'967'210, 386'267'783, 1'749'766'090},
                {7, 49, 302, 1'469, 7'361, 36'768, 179'740, 845'931, 3'963'671, 18'368'918, 84'967'210, 386'262'109, 1'749'707'352}
        };
        perft_suite::check(basic_successor<variants::czech, keep_duplicates_tag>{}, state, leafs[0]);
        perft_suite::check(basic_successor<variants::czech, drop_duplicates_tag>{}, state, leafs[1]);
}

BOOST_AUTO_TEST_CASE(Spanish)
{
        // The "Perft for all recognized draughts variants thread" on the FMJD forum
        // http://damforum.nl/bb3/viewtopic.php?f=53&t=2822

        auto const state = basic_state<test_variants::spanish_08x08>::initial();
        auto const leafs = std::vector<std::vector<std::uint64_t>>{
                {7, 49, 302, 1'469, 7'361, 36'473, 177'532, 828'783, 3'860'866, 17'743'464, 81'383'200, 365'734'003, 1'638'016'958},
                {7, 49, 302, 1'469, 7'361, 36'473, 177'532, 828'783, 3'860'866, 17'743'464, 81'383'200, 365'728'331, 1'637'958'247}
        };
        perft_suite::check(basic_successor<test_variants::spanish_08x08, keep_duplicates_tag>{}, state, leafs[0]);
        perft_suite::check(basic_successor<test_variants::spanish_08x08, drop_duplicates_tag>{}, state, leafs[1]);
}

BOOST_AUTO_TEST_CASE(Italian)
{
        // The "Perft for all recognized draughts variants thread" on the FMJD forum
        // http://damforum.nl/bb3/viewtopic.php?f=53&t=2822

        auto const state = basic_state<test_variants::italian_08x08>::initial();
        auto const leafs = std::vector<std::vector<std::uint64_t>>{
                {7, 49, 302, 1'469, 7'361, 36'473, 177'532, 828'783, 3'860'875, 17'761'384, 81'647'058, 367'917'147, 1'655'269'811},
                {7, 49, 302, 1'469, 7'361, 36'473, 177'532, 828'783, 3'860'875, 17'761'384, 81'647'058, 367'911'475, 1'655'211'086}
        };
        perft_suite::check(basic_successor<test_variants::italian_08x08, keep_duplicates_tag>{}, state, leafs[0]);
        perft_suite::check(basic_successor<test_variants::italian_08x08, drop_duplicates_tag>{}, state, leafs[1]);
}

BOOST_AUTO_TEST_CASE(Thai)
{
        // The "Perft for all recognized draughts variants thread" on the FMJD forum
        // http://damforum.nl/bb3/viewtopic.php?f=53&t=2822

        auto const state = basic_state<variants::thai>::initial(2);
        auto const leafs = std::vector<std::vector<std::uint64_t>>{
                {7, 49, 302, 1'469, 7'361, 36'768, 179'740, 845'931, 3'963'648, 18'363'523, 84'892'793, 385'719'334, 1'745'725'339},
                {7, 49, 302, 1'469, 7'361, 36'768, 179'740, 845'931, 3'963'648, 18'363'523, 84'892'793, 385'713'660, 1'745'666'630}
        };
        perft_suite::check(basic_successor<variants::thai, keep_duplicates_tag>{}, state, leafs[0]);
        perft_suite::check(basic_successor<variants::thai, drop_duplicates_tag>{}, state, leafs[1]);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
