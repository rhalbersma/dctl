//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/game.hpp>          // basic_game, game, objectives, terminal, terminal_type, utility
#include <ludi/dctl/state/color.hpp>   // color
#include <ludi/dctl/transition.hpp>    // basic_successor
#include <ludi/dctl/ui/pdn/state.hpp>  // read
#include <ludi/dctl/variant.hpp>       // variants
#include <ludi/tree/concepts/game.hpp> // game, game_action_t, game_player_t, game_state_t
#include <boost/test/unit_test.hpp>    // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_CASE, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_AUTO_TEST_SUITE_END
#include <concepts>                    // same_as
#include <optional>                    // nullopt

namespace {

using namespace ludi::dctl;

using international = game<variants::international>;
using giveaway      = game<variants::international, objectives::giveaway>;
using breakthrough  = game<variants::international, objectives::breakthrough>;

BOOST_AUTO_TEST_SUITE(Game)

// International draughts and its giveaway share their states and moves, and differ only in what the end is worth.
BOOST_AUTO_TEST_CASE(InternationalAndGiveawayAreGames)
{
        static_assert(ludi::tree::game<international> and ludi::tree::game<giveaway>);
        static_assert(std::same_as<ludi::tree::game_state_t<international>, ludi::tree::game_state_t<giveaway>>);
        static_assert(std::same_as<ludi::tree::game_action_t<international>, ludi::tree::game_action_t<giveaway>>);
        static_assert(std::same_as<ludi::tree::game_player_t<international>, color>);
        BOOST_CHECK(true);
}

// A game is its transition, terminal test and utility, and the alias spells the variant's successor and an objective.
BOOST_AUTO_TEST_CASE(AGameComposesItsTransitionTerminalAndUtility)
{
        static_assert(std::same_as<giveaway, basic_game<basic_successor<variants::international>, terminal<objectives::giveaway>, utility<objectives::giveaway>>>);
        static_assert(std::same_as<international::transition_type, basic_successor<variants::international>>);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(PlayStartsOnTheInitialPosition)
{
        constexpr auto g = international{};
        auto const s     = g.initial();
        BOOST_CHECK(g.terminal(s) == std::nullopt);
        BOOST_CHECK(not g.is_terminal(s));
        BOOST_CHECK_EQUAL(g.utility(s, color::white), 0);
        BOOST_CHECK_EQUAL(g.transition().size(s), 9);
}

// White to move without a piece: the side to move has no action left, losing the game and winning the giveaway.
BOOST_AUTO_TEST_CASE(NoActionLeftLosesOrWinsTheGiveaway)
{
        constexpr auto standard = international{};
        constexpr auto misere   = giveaway{};
        auto const s            = pdn::read<variants::international>{}("W:W:B1");
        BOOST_CHECK(standard.terminal(s) == terminal_type::no_action_left);
        BOOST_CHECK(misere.terminal(s) == terminal_type::no_action_left);
        BOOST_CHECK(standard.is_terminal(s) and misere.is_terminal(s));
        BOOST_CHECK_EQUAL(standard.utility(s, color::white), -1);
        BOOST_CHECK_EQUAL(standard.utility(s, color::black), +1);
        BOOST_CHECK_EQUAL(misere.utility(s, color::white), +1);
        BOOST_CHECK_EQUAL(misere.utility(s, color::black), -1);
}

// The first king wins a breakthrough for its owner, whoever is to move.
BOOST_AUTO_TEST_CASE(TheFirstKingWinsTheBreakthrough)
{
        constexpr auto g = breakthrough{};
        for (auto const* const fen : {"W:WK1:B20", "B:WK1:B20"}) {
                auto const s = pdn::read<variants::international>{}(fen);
                BOOST_CHECK(g.terminal(s) == terminal_type::first_king);
                BOOST_CHECK_EQUAL(g.utility(s, color::white), +1);
                BOOST_CHECK_EQUAL(g.utility(s, color::black), -1);
                BOOST_CHECK(not international{}.is_terminal(s));
        }
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
