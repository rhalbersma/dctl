//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <dctl/core/model.hpp>             // basic_model, basic_retro_transition, basic_transition
#include <dctl/core/rules/type_traits.hpp> // drop_duplicates_tag, keep_duplicates_tag
#include <dctl/core/state.hpp>             // basic_state
#include <dctl/core/variant.hpp>           // variants
#include <tabula/game/action.hpp>          // action
#include <tabula/game/perft.hpp>           // divide, perft
#include <tabula/game/state.hpp>           // state
#include <tabula/game/transition.hpp>      // transition, transition_action_t, transition_state_t
#include <boost/test/unit_test.hpp>        // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_CASE, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_AUTO_TEST_SUITE_END
#include <algorithm>                       // any_of
#include <concepts>                        // regular, same_as
#include <cstddef>                         // size_t
#include <map>                             // map
#include <numeric>                         // accumulate
#include <ranges>                          // empty, size

namespace {

using namespace dctl::core;

using international_state = basic_state<variants::international>;
using frisian_state       = basic_state<variants::frisian>;

BOOST_AUTO_TEST_SUITE(ModelTransition)

BOOST_AUTO_TEST_CASE(StatesAndActionsKeyOrderedContainers)
{
        static_assert(tabula::state<international_state> and tabula::state<frisian_state>);
        static_assert(std::regular<international_state> and std::regular<tabula::transition_action_t<basic_transition<variants::international>>>);
        static_assert(tabula::action<tabula::transition_action_t<basic_transition<variants::frisian>>>);
        auto const state = international_state::initial();
        auto successors  = std::map<tabula::transition_action_t<basic_transition<variants::international>>, international_state>();
        constexpr auto t = basic_transition<variants::international>{};
        for (auto const& a : t.generate(state)) {
                successors.emplace(a, t.apply(state, a));
        }
        BOOST_CHECK_EQUAL(successors.size(), 9);
}

// The move generators keep or drop duplicate captures and unmake moves alike, each over a variant's states.
BOOST_AUTO_TEST_CASE(EachVariantHasForwardAndRetroTransitions)
{
        static_assert(tabula::transition<basic_transition<variants::international, keep_duplicates_tag>>);
        static_assert(tabula::transition<basic_transition<variants::international, drop_duplicates_tag>>);
        static_assert(tabula::transition<basic_transition<variants::frisian>>);
        static_assert(tabula::transition<basic_retro_transition<variants::international>>);
        static_assert(std::same_as<tabula::transition_state_t<basic_retro_transition<variants::international>>, international_state>);
        static_assert(std::same_as<tabula::transition_action_t<basic_retro_transition<variants::international>>, tabula::transition_action_t<basic_transition<variants::international>>>);
        BOOST_CHECK(true);
}

// A move generator serves every variant, so it names no state type and is not passed where a transition is asked for.
BOOST_AUTO_TEST_CASE(AMoveGeneratorIsNotATransition)
{
        static_assert(not tabula::transition<basic_model<drop_duplicates_tag>>);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(SizeAndEmptyAgreeWithTheGeneratedActions)
{
        constexpr auto t = basic_transition<variants::international>{};
        auto const state = international_state::initial();
        BOOST_CHECK_EQUAL(t.size(state), std::ranges::size(t.generate(state)));
        BOOST_CHECK_EQUAL(t.empty(state), std::ranges::empty(t.generate(state)));
        for (auto const& a : t.generate(state)) {
                auto const next = t.apply(state, a);
                BOOST_CHECK_EQUAL(t.size(next), std::ranges::size(t.generate(next)));
        }
}

// A retraction is the reversed move, so each quiet move is undone by one of the retractions out of where it leads.
BOOST_AUTO_TEST_CASE(EachMoveIsUndoneByARetraction)
{
        constexpr auto forward = basic_transition<variants::international>{};
        constexpr auto retro   = basic_retro_transition<variants::international>{};
        auto const state       = international_state::initial();
        for (auto const& a : forward.generate(state)) {
                auto const next = forward.apply(state, a);
                BOOST_CHECK(std::ranges::any_of(retro.generate(next), [&](auto const& b) -> bool { return retro.apply(next, b) == state; }));
        }
}

BOOST_AUTO_TEST_CASE(DivideSplitsPerftByTheFirstAction)
{
        constexpr auto t     = basic_transition<variants::international>{};
        auto const state     = international_state::initial();
        auto const subtotals = tabula::divide(t, state, 3);
        BOOST_CHECK_EQUAL(subtotals.size(), 9);
        auto const total = std::accumulate(subtotals.begin(), subtotals.end(), 0UZ, [](std::size_t sum, auto const& entry) -> std::size_t { return sum + entry.second; });
        BOOST_CHECK_EQUAL(total, tabula::perft(t, state, 3));
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
