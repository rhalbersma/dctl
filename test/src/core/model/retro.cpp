//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <core/variants.hpp>          // test_variants
#include <dctl/core/model.hpp>        // keep_duplicates_gen, predecessor, retro_gen, successor
#include <dctl/core/state.hpp>        // basic_state
#include <dctl/core/ui/pdn/state.hpp> // read
#include <dctl/core/variant.hpp>      // variants
#include <boost/test/unit_test.hpp>   // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_CASE, BOOST_CHECK, BOOST_AUTO_TEST_SUITE_END
#include <algorithm>                  // any_of
#include <cstddef>                    // size_t

namespace {

using namespace dctl::core;

// Every retraction is taken back by a quiet move, unless compulsory capture rules that move out in the predecessor.
auto check_retractions_undone(auto const& after, auto const& retractions)
        -> void
{
        for (auto const& retraction : retractions) {
                auto const before = predecessor(after, retraction);
                auto const moves  = keep_duplicates_gen.generate(before);
                if (moves.empty() or moves.front().is_jump()) {
                        continue;
                }
                BOOST_CHECK(std::ranges::any_of(moves, [&](auto const& move) {
                        return successor(before, move) == after;
                }));
        }
}

// Every quiet move that does not promote is taken back by a retraction, and each of its retractions is undone in turn.
auto check_retractions(auto const& state, int depth, std::size_t& num_checked)
        -> void
{
        for (auto const& action : keep_duplicates_gen.generate(state)) {
                auto const after = successor(state, action);
                if (not action.is_jump() and not action.is_promotion()) {
                        auto const retractions = retro_gen.generate(after);
                        BOOST_CHECK_EQUAL(retractions.size(), retro_gen.count(after));
                        BOOST_CHECK(retro_gen.detect(after));
                        BOOST_CHECK(std::ranges::any_of(retractions, [&](auto const& retraction) {
                                return predecessor(after, retraction) == state;
                        }));
                        check_retractions_undone(after, retractions);
                        ++num_checked;
                }
                if (depth > 1) {
                        check_retractions(after, depth - 1, num_checked);
                }
        }
}

template<variant const& V>
auto check(char const* const fen, int depth)
        -> void
{
        auto num_checked = 0UZ;
        check_retractions(pdn::read<V>{}(fen), depth, num_checked); // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
        BOOST_CHECK(num_checked > 0);
}

template<variant const& V>
auto check_initial(int depth)
        -> void
{
        auto num_checked = 0UZ;
        check_retractions(basic_state<V>::initial(), depth, num_checked); // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
        BOOST_CHECK(num_checked > 0);
}

// The depths the initial position is searched to on the 8x8 boards and on the 6x6 micro boards.
constexpr auto small_board_depth = 5;
constexpr auto micro_board_depth = 8;

BOOST_AUTO_TEST_SUITE(ModelRetro)

BOOST_AUTO_TEST_CASE(International)
{
        check_initial<variants::international>(4);
        check<variants::international>("W:WK46,K28,31,36:BK5,K23,17,15", 3);
        check<variants::international>("B:WK46,K28,31,36:BK5,K23,17,15", 3);
}

BOOST_AUTO_TEST_CASE(Frisian)
{
        check_initial<variants::frisian>(4);
        check<variants::frisian>("W:WK46,K28,31,36:BK5,K23,17,15", 3);
}

BOOST_AUTO_TEST_CASE(Checkers)
{
        check_initial<variants::checkers>(small_board_depth);
        check<variants::checkers>("W:WK29,K14,22,25:BK4,K18,10,7", 4);
        check<variants::checkers>("B:WK29,K14,22,25:BK4,K18,10,7", 4);
}

BOOST_AUTO_TEST_CASE(Russian)
{
        check_initial<variants::russian>(small_board_depth);
        check<variants::russian>("W:WK29,K14,22,25:BK4,K18,10,7", 4);
}

BOOST_AUTO_TEST_CASE(Italian)
{
        check_initial<variants::italian>(small_board_depth);
        check<variants::italian>("W:WK29,K14,22,25:BK4,K18,10,7", 4);
}

BOOST_AUTO_TEST_CASE(Thai)
{
        check_initial<variants::thai>(small_board_depth);
        check<variants::thai>("W:WK29,K14,22,25:BK4,K18,10,7", 4);
}

BOOST_AUTO_TEST_CASE(Micro)
{
        check_initial<test_variants::international_06x06>(micro_board_depth);
        check_initial<test_variants::checkers_06x06>(micro_board_depth);
        check<test_variants::international_06x06>("W:WK16,K13,11:BK3,K6,8", 4);
        check<test_variants::checkers_06x06>("W:WK16,K13,11:BK3,K6,8", 4);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
