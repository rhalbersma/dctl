//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/state/basic_state.hpp>        // basic_state
#include <ludi/dctl/state/hash.hpp>               // IWYU pragma: keep; tag_invoke
#include <ludi/dctl/transition.hpp>               // basic_successor
#include <ludi/dctl/ui/pdn/state.hpp>             // read
#include <ludi/dctl/variant.hpp>                  // variant, variants
#include <xstd/misc/functional/digest.hpp>        // digest
#include <xstd/misc/functional/hash2_zobrist.hpp> // hash2_zobrist
#include <boost/test/unit_test.hpp>               // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <cstddef>                                // size_t
#include <random>                                 // mt19937, uniform_int_distribution

namespace {

using namespace ludi::dctl;

// The words of the largest state's message: three bitboards of two words, the counted kings and the side to move.
constexpr auto num_words = 8UZ;

template<class State>
using zobrist = xstd::digest<State, xstd::hash2_zobrist<num_words>>;

// Of every action, the delta makes it, takes it back and updates the hash.
template<class State>
auto check_deltas(State const& s)
        -> void
{
        using transition = basic_successor<State::spec>;
        for (auto const& a : transition::actions(s)) {
                auto const next  = transition::result(s, a);
                auto const delta = s.delta(a);
                auto made        = s;
                made ^= delta;
                BOOST_CHECK(made == next);
                BOOST_CHECK_EQUAL(zobrist<State>()(s) ^ zobrist<State>()(delta), zobrist<State>()(next));
                made ^= delta;
                BOOST_CHECK(made == s);
        }
}

// Along games of random actions, a new one whenever the last is over.
template<variant const& V>
auto check_random_games(basic_state<V> const& start) // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
        -> void
{
        using transition           = basic_successor<V>; // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
        constexpr auto num_states  = 2'000;
        constexpr auto game_length = 200;
        auto generator             = std::mt19937(); // NOLINT(cert-msc32-c,cert-msc51-cpp,bugprone-random-generator-seed): the same games every run
        auto s                     = start;
        for (auto i = 0; i < num_states; ++i) {
                check_deltas(s);
                auto const actions = transition::actions(s);
                if (actions.empty() or i % game_length == 0) {
                        s = start;
                } else {
                        s.make(actions[std::uniform_int_distribution<std::size_t>(0, actions.size() - 1)(generator)]);
                }
        }
}

BOOST_AUTO_TEST_SUITE(Delta)

BOOST_AUTO_TEST_CASE(MakesTakesBackAndHashesEveryActionOfRandomGames)
{
        check_random_games<variants::international>(basic_state<variants::international>::initial());
        check_random_games<variants::brazilian>(basic_state<variants::brazilian>::initial());
        check_random_games<variants::canadian>(basic_state<variants::canadian>::initial());
        check_random_games<variants::killer>(basic_state<variants::killer>::initial());
        check_random_games<variants::frisian>(basic_state<variants::frisian>::initial());
        check_random_games<variants::checkers>(basic_state<variants::checkers>::initial());
        check_random_games<variants::czech>(basic_state<variants::czech>::initial());
        check_random_games<variants::italian>(basic_state<variants::italian>::initial());
        check_random_games<variants::russian>(basic_state<variants::russian>::initial());
        check_random_games<variants::spanish>(basic_state<variants::spanish>::initial());
        check_random_games<variants::thai>(basic_state<variants::thai>::initial());
}

// Kings of both sides beside pawns, so that both are counted, captured and restricted.
BOOST_AUTO_TEST_CASE(FollowsTheCountedKings)
{
        check_random_games<variants::frisian>(pdn::read<variants::frisian>{}("W:B1,2,K43,K10:W49,50,K46,K5"));
}

// A king that captures all round a square and ends where it began.
BOOST_AUTO_TEST_CASE(LeavesAKingThatReturnsToItsSquare)
{
        using transition = basic_successor<variants::international>;
        for (auto const* const fen : {"W:B27,30,7,44:WK35", "W:B24,17,44,32:WK35", "W:B33,30,12,40:WK35", "W:B41,29,14,31:WK9"}) {
                auto const s = pdn::read<variants::international>{}(fen);
                BOOST_CHECK(not transition::all_of(s, [](auto const& a) -> bool { return a.from() != a.dest(); }));
                check_deltas(s);
        }
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
