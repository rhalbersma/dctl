//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/rules/type_traits.hpp> // keep_duplicates_tag
#include <ludi/dctl/transition.hpp>        // basic_predecessor, basic_successor
#include <ludi/dctl/ui/pdn/state.hpp>      // read
#include <ludi/dctl/variant.hpp>           // variants
#include <boost/test/unit_test.hpp>        // BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                       // equal
#include <cstddef>                         // size_t
#include <tuple>                           // tuple
#include <vector>                          // vector

namespace {

using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(Transition)

using Successors = std::tuple<
        basic_successor<variants::international>,
        basic_successor<variants::frisian>,
        basic_successor<variants::italian>,
        basic_successor<variants::checkers, keep_duplicates_tag>>;

template<class T>
void check_all_of(typename T::state_type const& s)
{
        auto const actions = T::actions(s);

        auto visited = std::vector<typename T::action_type>();
        BOOST_CHECK(T::all_of(s, [&](auto const& a) -> bool {
                visited.push_back(a);
                return true;
        }));
        BOOST_CHECK(std::ranges::equal(visited, actions));

        // The first action that fails is the last one visited.
        for (auto n = 1UZ; n <= actions.size(); ++n) {
                auto calls = 0UZ;
                BOOST_CHECK(not T::all_of(s, [&](auto const& a) -> bool {
                        auto const i = calls++;
                        return i + 1 != n and a == actions[i];
                }));
                BOOST_CHECK_EQUAL(calls, n);
        }
}

// Plays on from a state with every third action.
template<class T, class U>
// NOLINTNEXTLINE(misc-no-recursion): a depth-limited tree walk recurses once per ply
void walk(typename T::state_type const& s, std::size_t depth)
{
        check_all_of<T>(s);
        check_all_of<U>(s);
        if (depth == 0) {
                return;
        }
        auto const actions = T::actions(s);
        for (auto i = depth % 3; i < actions.size(); i += 3) {
                walk<T, U>(T::result(s, actions[i]), depth - 1);
        }
}

BOOST_AUTO_TEST_CASE_TEMPLATE(AllOfVisitsTheActionsInOrderUntilOneFails, T, Successors)
{
        using retro          = basic_predecessor<T::state_type::spec>;
        constexpr auto depth = 7UZ;
        walk<T, retro>(T::state_type::initial(), depth);
        walk<T, retro>(pdn::read<T::state_type::spec>()("W:WK29,K30,22:BK3,10"), depth - 2);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
