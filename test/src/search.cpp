//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl.hpp>                      // the whole library beside the search
#include <ludi/dctl/detail/search/table.hpp>  // cache, state_hash, table_ref
#include <ludi/dctl/eval.hpp>                 // score
#include <ludi/dctl/search.hpp>               // goal, objective, objectives, terminal_value
#include <ludi/dctl/state.hpp>                // basic_state
#include <ludi/dctl/transition.hpp>           // basic_successor
#include <ludi/dctl/ui/pdn/state.hpp>         // read
#include <ludi/dctl/variant.hpp>              // international
#include <ludi/tree/search/score.hpp>         // loss_value, win_value
#include <ludi/tree/search/transposition.hpp> // bound, transposition
#include <search/fixture.hpp>                 // fixture
#include <boost/test/unit_test.hpp>           // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_FIXTURE_TEST_CASE
#include <optional>                           // nullopt
#include <vector>                             // vector

namespace {

using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(Search)

using state     = basic_state<variants::international>;
using successor = basic_successor<variants::international>;
using read      = pdn::read<variants::international>;

using small_fixture = search_suite::fixture<state, search_suite::small_table>;

// The longest wins of a few endgames of at most four pieces, as an endgame database gives them.
BOOST_FIXTURE_TEST_CASE(FindsTheLongestWins, small_fixture)
{
        constexpr auto plies = 7;
        run(std::vector<test>{
                {"W:W10:BK46", 3},
                {"W:WK10:BK5", 3},
                {"W:W14:BK10,K46", 3},
                {"W:WK42:B22", plies},
                {"W:W6,7:BK45", plies},
                {"W:WK1,K7:BK50", plies},
                {"W:W6,12:BK7,K45", plies}
        });
}

// A line in the table orders the search, whether it wins or not, and leaves the score to it.
BOOST_FIXTURE_TEST_CASE(ALineOnlyOrdersTheSearch, small_fixture)
{
        constexpr auto plies = 7;
        run(std::vector<test>{
                {"W:WK42:B22", plies, "42-37 22-27 37-26 27-32 26-42 32-37 42x31"},
                {"W:WK42:B22", plies, "42-29 22-27"}
        });
}

// Each state finds its own result, and none finds that of a state with another side to move or another king.
BOOST_AUTO_TEST_CASE(TheTableTellsStatesApart)
{
        auto cache        = detail::search::cache();
        auto table        = detail::search::table_ref(&cache);
        auto const hash   = detail::search::state_hash<state>();
        auto const states = std::vector{
                read{}("W:W31:B20"),
                read{}("B:W31:B20"),
                read{}("W:WK31:B20"),
                read{}("W:W31:BK20"),
                read{}("W:W20:B31"),
                state::initial()
        };
        for (auto depth = 1; auto const& s : states) {
                BOOST_CHECK(table.find(hash(s)) == nullptr);
                table.insert(hash(s), ludi::tree::transposition(0, ludi::tree::bound::exact, depth++, 0));
        }
        for (auto depth = 1; auto const& s : states) {
                auto const* const entry = table.find(hash(s));
                BOOST_CHECK(entry != nullptr and entry->depth() == depth);
                ++depth;
        }
}

BOOST_AUTO_TEST_CASE(TheObjectiveScoresTheEndOfPlay)
{
        static constexpr auto misere_breakthrough = objective{.goal = goal::first_king, .is_misere = true};

        auto const no_pieces = read{}("W:W:B20");
        BOOST_CHECK(terminal_value<objectives::standard>(successor{}, no_pieces) == ludi::tree::loss_value(0));
        BOOST_CHECK(terminal_value<objectives::giveaway>(successor{}, no_pieces) == ludi::tree::win_value(0));
        BOOST_CHECK(terminal_value<objectives::breakthrough>(successor{}, no_pieces) == ludi::tree::loss_value(0));

        auto const black_king = read{}("W:W31:BK20");
        BOOST_CHECK(terminal_value<objectives::standard>(successor{}, black_king) == std::nullopt);
        BOOST_CHECK(terminal_value<objectives::breakthrough>(successor{}, black_king) == ludi::tree::loss_value(0));
        BOOST_CHECK(terminal_value<misere_breakthrough>(successor{}, black_king) == ludi::tree::win_value(0));

        // Nor does it matter whose turn it is.
        BOOST_CHECK(terminal_value<objectives::breakthrough>(successor{}, read{}("B:W31:BK20")) == ludi::tree::win_value(0));
        BOOST_CHECK(terminal_value<objectives::breakthrough>(successor{}, read{}("W:WK31:BK20")) == std::nullopt);
}

BOOST_AUTO_TEST_CASE(AGiveawayIsPlayedToLosePiecesButNotGround)
{
        auto const a_man_ahead = read{}("W:W31,32:B20");
        BOOST_CHECK_GT(eval::score(a_man_ahead), 0);
        BOOST_CHECK_LT(eval::score<objectives::giveaway>(a_man_ahead), 0);

        auto const further_ahead = read{}("W:W22:B15");
        BOOST_CHECK_GT(eval::score(further_ahead), 0);
        BOOST_CHECK_EQUAL(eval::score<objectives::giveaway>(further_ahead), eval::score(further_ahead));
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
