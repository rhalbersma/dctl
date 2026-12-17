//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <dctl/core/game.hpp>         // basic_game, objectives
#include <dctl/core/state/color.hpp>  // color
#include <dctl/core/ui/pdn/state.hpp> // read
#include <dctl/core/variant.hpp>      // variants
#include <tabula/game/game.hpp>       // game, game_action_t, game_player_t, game_state_t
#include <boost/test/unit_test.hpp>   // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_CASE, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_AUTO_TEST_SUITE_END
#include <concepts>                   // same_as

namespace {

using namespace dctl::core;

using international = basic_game<variants::international>;
using giveaway      = basic_game<variants::international, objectives::giveaway>;

BOOST_AUTO_TEST_SUITE(Game)

// International draughts and its giveaway share their states and moves, and differ only in what the end is worth.
BOOST_AUTO_TEST_CASE(InternationalAndGiveawayAreGames)
{
        static_assert(tabula::game<international> and tabula::game<giveaway>);
        static_assert(std::same_as<tabula::game_state_t<international>, tabula::game_state_t<giveaway>>);
        static_assert(std::same_as<tabula::game_action_t<international>, tabula::game_action_t<giveaway>>);
        static_assert(std::same_as<tabula::game_player_t<international>, color>);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(PlayStartsOnTheInitialPosition)
{
        constexpr auto g = international{};
        auto const s     = g.initial();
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
        BOOST_CHECK(standard.is_terminal(s) and misere.is_terminal(s));
        BOOST_CHECK_EQUAL(standard.utility(s, color::white), -1);
        BOOST_CHECK_EQUAL(standard.utility(s, color::black), +1);
        BOOST_CHECK_EQUAL(misere.utility(s, color::white), +1);
        BOOST_CHECK_EQUAL(misere.utility(s, color::black), -1);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
