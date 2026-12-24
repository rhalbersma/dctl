//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <search/fixture.hpp>
#include <ludi/dctl.hpp>
#include <ludi/dctl/ui/pdn/state.hpp> // read
#include <ludi/tree/search/score.hpp> // win_value
#include <boost/test/unit_test.hpp>

using namespace ludi::dctl;

namespace {

BOOST_AUTO_TEST_SUITE(SearchEGDBfrisian)

using F = search_suite::fixture<basic_state<variants::frisian>>;

// H. Walinga, Secrets of an endgame (1976), whose tentative conclusion is a draw. The limit of three moves in a row by the
// same king makes it one: from six moves onwards White wins, in 39 plies.
// https://damforum.nl/viewtopic.php?t=2911
// https://www.frisiandraughts.com/images/files/Frysl%C3%A2n%20Open%202020.pdf
constexpr auto walinga = "W:WK46,28:BK43";

template<int N>
inline constexpr auto rules_with_limit = [] -> rules {
        auto r               = rule_sets::frisian;
        r.max_same_king_move = N;
        return r;
}();

template<int N>
inline constexpr auto variant_with_limit = variant{.rules = rules_with_limit<N>, .board = variants::frisian.board};

BOOST_FIXTURE_TEST_CASE(WalingaIsNotWonWithinTheLimit, F)
{
        constexpr auto plies = 41;
        BOOST_CHECK_LT(m_search.analyze(basic_successor<variants::frisian>{}, pdn::read<variants::frisian>{}(walinga), plies), ludi::tree::win_value(plies));
}

constexpr auto limit = 6;

using G = search_suite::fixture<basic_state<variant_with_limit<limit>>>;

BOOST_FIXTURE_TEST_CASE(WalingaIsWonWithALimitOfSix, G)
{
        // Two plies beyond the win, which a deeper search has to keep.
        constexpr auto plies = 41;
        BOOST_CHECK_EQUAL(m_search.analyze(basic_successor<variant_with_limit<limit>>{}, pdn::read<variant_with_limit<limit>>{}(walinga), plies), ludi::tree::win_value(plies - 2));
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
