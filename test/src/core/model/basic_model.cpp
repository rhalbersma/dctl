//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <dctl/core/model.hpp>      // drop_duplicates_gen, keep_duplicates_gen
#include <dctl/core/state.hpp>      // basic_state
#include <dctl/core/variant.hpp>    // frisian, international
#include <tabula/game/model.hpp>    // count, detect, transition_model
#include <tabula/game/perft.hpp>    // divide, perft
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_CASE, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_AUTO_TEST_SUITE_END
#include <cstddef>                  // size_t
#include <numeric>                  // accumulate

namespace {

using namespace dctl::core;

using international_state = basic_state<variants::international>;
using frisian_state       = basic_state<variants::frisian>;

BOOST_AUTO_TEST_SUITE(ModelBasicModel)

// The move generator is a transition model, keeping or dropping duplicate captures alike.
BOOST_AUTO_TEST_CASE(IsATransitionModel)
{
        static_assert(tabula::transition_model<basic_model<keep_duplicates_tag>, international_state>);
        static_assert(tabula::transition_model<basic_model<drop_duplicates_tag>, international_state>);
        static_assert(tabula::transition_model<basic_model<drop_duplicates_tag>, frisian_state>);
        BOOST_CHECK(true);
}

// The generator's own count and detect agree with the actions it lists.
BOOST_AUTO_TEST_CASE(CountAndDetectAgreeWithTheActions)
{
        auto const state = international_state::initial();
        BOOST_CHECK_EQUAL(tabula::count(drop_duplicates_gen, state), drop_duplicates_gen.actions(state).size());
        BOOST_CHECK(tabula::detect(drop_duplicates_gen, state));
}

BOOST_AUTO_TEST_CASE(DivideSplitsPerftByTheFirstAction)
{
        auto const state     = international_state::initial();
        auto const subtotals = tabula::divide(drop_duplicates_gen, state, 3);
        BOOST_CHECK_EQUAL(subtotals.size(), 9);
        auto const total = std::accumulate(subtotals.begin(), subtotals.end(), 0UZ, [](std::size_t sum, auto const& entry) -> std::size_t { return sum + entry.second; });
        BOOST_CHECK_EQUAL(total, tabula::perft(drop_duplicates_gen, state, 3));
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
