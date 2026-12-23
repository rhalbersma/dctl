//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/rules/type_traits.hpp>   // drop_duplicates_tag, keep_duplicates_tag
#include <ludi/dctl/state.hpp>               // basic_state
#include <ludi/dctl/transition.hpp>          // basic_predecessor, basic_successor
#include <ludi/dctl/variant.hpp>             // variants
#include <ludi/tree/concepts/transition.hpp> // transition, transition_action_t, transition_state_t
#include <ludi/tree/algorithm/perft.hpp>     // divide, perft
#include <boost/test/unit_test.hpp>          // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_CASE, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_AUTO_TEST_SUITE_END
#include <algorithm>                         // any_of
#include <compare>                           // strong_ordering, three_way_comparable
#include <concepts>                          // regular, same_as
#include <cstddef>                           // size_t
#include <map>                               // map
#include <numeric>                           // accumulate
#include <ranges>                            // empty, size

namespace {

using namespace ludi::dctl;

using international_state = basic_state<variants::international>;
using frisian_state       = basic_state<variants::frisian>;

BOOST_AUTO_TEST_SUITE(Transition)

BOOST_AUTO_TEST_CASE(StatesAndActionsKeyOrderedContainers)
{
        static_assert(std::regular<international_state> and std::three_way_comparable<international_state, std::strong_ordering>);
        static_assert(std::regular<frisian_state> and std::three_way_comparable<frisian_state, std::strong_ordering>);
        static_assert(std::regular<international_state> and std::regular<ludi::tree::transition_action_t<basic_successor<variants::international>>>);
        using frisian_action = ludi::tree::transition_action_t<basic_successor<variants::frisian>>;
        static_assert(std::regular<frisian_action> and std::three_way_comparable<frisian_action, std::strong_ordering>);
        auto const state = international_state::initial();
        auto successors  = std::map<ludi::tree::transition_action_t<basic_successor<variants::international>>, international_state>();
        using t          = basic_successor<variants::international>;
        for (auto const& a : t::actions(state)) {
                successors.emplace(a, t::result(state, a));
        }
        BOOST_CHECK_EQUAL(successors.size(), 9);
}

// A successor, with duplicate captures kept or dropped, and a predecessor model the transition over a variant's states.
BOOST_AUTO_TEST_CASE(SuccessorsAndPredecessorsAreTransitions)
{
        static_assert(ludi::tree::transition<basic_successor<variants::international, keep_duplicates_tag>>);
        static_assert(ludi::tree::transition<basic_successor<variants::international, drop_duplicates_tag>>);
        static_assert(ludi::tree::transition<basic_successor<variants::frisian>>);
        static_assert(ludi::tree::transition<basic_predecessor<variants::international>>);
        static_assert(std::same_as<ludi::tree::transition_state_t<basic_predecessor<variants::international>>, international_state>);
        static_assert(std::same_as<ludi::tree::transition_action_t<basic_predecessor<variants::international>>, ludi::tree::transition_action_t<basic_successor<variants::international>>>);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(SizeAndEmptyAgreeWithTheGeneratedActions)
{
        using t          = basic_successor<variants::international>;
        auto const state = international_state::initial();
        BOOST_CHECK_EQUAL(t::size(state), std::ranges::size(t::actions(state)));
        BOOST_CHECK_EQUAL(t::empty(state), std::ranges::empty(t::actions(state)));
        for (auto const& a : t::actions(state)) {
                auto const next = t::result(state, a);
                BOOST_CHECK_EQUAL(t::size(next), std::ranges::size(t::actions(next)));
        }
}

// A retraction is the reversed move, so each quiet move is undone by one of the retractions out of where it leads.
BOOST_AUTO_TEST_CASE(EachMoveIsUndoneByARetraction)
{
        using forward    = basic_successor<variants::international>;
        using retro      = basic_predecessor<variants::international>;
        auto const state = international_state::initial();
        for (auto const& a : forward::actions(state)) {
                auto const next = forward::result(state, a);
                BOOST_CHECK(std::ranges::any_of(retro::actions(next), [&](auto const& b) -> bool { return retro::result(next, b) == state; }));
        }
}

BOOST_AUTO_TEST_CASE(DivideSplitsPerftByTheFirstAction)
{
        constexpr auto t     = basic_successor<variants::international>{};
        auto const state     = international_state::initial();
        auto const subtotals = ludi::tree::divide(t, state, 3);
        BOOST_CHECK_EQUAL(subtotals.size(), 9);
        auto const total = std::accumulate(subtotals.begin(), subtotals.end(), 0UZ, [](std::size_t sum, auto const& entry) -> std::size_t { return sum + entry.second; });
        BOOST_CHECK_EQUAL(total, ludi::tree::perft(t, state, 3));
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
