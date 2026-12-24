//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/state.hpp>               // basic_state
#include <ludi/dctl/state/piece.hpp>         // piece
#include <ludi/dctl/transition.hpp>          // basic_jumps, basic_king_moves, basic_pawn_moves, basic_promotions, basic_successor
#include <ludi/dctl/ui/pdn/state.hpp>        // read
#include <ludi/dctl/variant.hpp>             // variants
#include <ludi/tree/concepts/transition.hpp> // transition
#include <boost/test/unit_test.hpp>          // BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_CHECK_GT
#include <algorithm>                         // copy_if, equal
#include <cstddef>                           // size_t
#include <iterator>                          // back_inserter
#include <tuple>                             // tuple
#include <vector>                            // vector

namespace {

using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(Transition)

using Successors = std::tuple<
        basic_successor<variants::international>,
        basic_successor<variants::frisian>,
        basic_successor<variants::italian>,
        basic_successor<variants::checkers>>;

// A stage has the actions it is about, in the order in which the successor has them.
template<class Stage>
void check_stage(typename Stage::state_type const& s, auto const& all, auto is_in_stage)
{
        static_assert(ludi::tree::transition<Stage>);
        auto expected = std::vector<typename Stage::action_type>();
        std::ranges::copy_if(all, std::back_inserter(expected), is_in_stage);
        BOOST_CHECK(std::ranges::equal(Stage::actions(s), expected));
        BOOST_CHECK_EQUAL(Stage::size(s), expected.size());
        BOOST_CHECK_EQUAL(Stage::empty(s), expected.empty());
        auto visited = std::vector<typename Stage::action_type>();
        BOOST_CHECK(Stage::all_of(s, [&](auto const& a) -> bool {
                visited.push_back(a);
                return true;
        }));
        BOOST_CHECK(visited == expected);
}

struct counts
{
        std::size_t jumps, promotions, pawn_moves, king_moves;
};

// NOLINTBEGIN(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized

// Plays on from a state with every third action.
template<variant const& V>
// NOLINTNEXTLINE(misc-no-recursion): a depth-limited tree walk recurses once per ply
void walk(basic_state<V> const& s, std::size_t depth, counts& met)
{
        using T        = basic_successor<V>;
        auto const all = T::actions(s);
        check_stage<basic_jumps<V>>(s, all, [](auto const& a) -> bool { return a.is_jump(); });
        if (basic_jumps<V>::empty(s)) {
                check_stage<basic_promotions<V>>(s, all, [](auto const& a) -> bool { return a.is_promotion(); });
                check_stage<basic_pawn_moves<V>>(s, all, [](auto const& a) -> bool { return a.with() == piece::pawn and not a.is_promotion(); });
                check_stage<basic_king_moves<V>>(s, all, [](auto const& a) -> bool { return a.with() == piece::king; });
                met.promotions += basic_promotions<V>::size(s);
                met.pawn_moves += basic_pawn_moves<V>::size(s);
                met.king_moves += basic_king_moves<V>::size(s);
        } else {
                met.jumps += basic_jumps<V>::size(s);
        }
        if (depth == 0) {
                return;
        }
        for (auto i = depth % 3; i < all.size(); i += 3) {
                walk<V>(T::result(s, all[i]), depth - 1, met);
        }
}

BOOST_AUTO_TEST_CASE_TEMPLATE(StagesPartitionTheActions, T, Successors)
{
        constexpr auto depth           = 6UZ;
        static constexpr auto const& V = T::state_type::spec;
        auto met                       = counts();
        walk<V>(T::state_type::initial(), depth, met);
        walk<V>(pdn::read<V>()("W:WK29,9,10,22:BK4,19,23"), depth, met);
        walk<V>(pdn::read<V>()("W:WK32,9,30:B12,K2"), depth, met);
        BOOST_CHECK_GT(met.jumps, 0);
        BOOST_CHECK_GT(met.promotions, 0);
        BOOST_CHECK_GT(met.pawn_moves, 0);
        BOOST_CHECK_GT(met.king_moves, 0);
}

// NOLINTEND(readability-redundant-parentheses)

BOOST_AUTO_TEST_SUITE_END()

} // namespace
