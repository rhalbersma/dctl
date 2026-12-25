//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/board.hpp>               // basic_board, boards
#include <ludi/dctl/detail/search/table.hpp> // state_hash
#include <ludi/dctl/state/basic_state.hpp>   // basic_state, nullmove
#include <ludi/dctl/state/hash.hpp>          // IWYU pragma: keep; tag_invoke
#include <ludi/dctl/state/position.hpp>      // position
#include <ludi/dctl/transition.hpp>          // basic_successor
#include <ludi/dctl/ui/pdn/state.hpp>        // read
#include <ludi/dctl/util/type_traits.hpp>    // mask_t, set_t, square_t
#include <ludi/dctl/variant.hpp>             // variants
#include <xstd/misc/functional/hash.hpp>     // hash
#include <boost/hash2/fnv1a.hpp>             // fnv1a_64
#include <boost/hash2/hash_append.hpp>       // hash_append
#include <boost/hash2/xxhash.hpp>            // xxhash_64
#include <boost/test/unit_test.hpp>          // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_CHECK_LT
#include <algorithm>                         // sort, unique
#include <cmath>                             // abs, sqrt
#include <cstddef>                           // size_t
#include <cstdint>                           // uint64_t
#include <format>                            // format
#include <string>                            // string
#include <vector>                            // vector

namespace {

using namespace ludi::dctl;

template<variant const& V>
auto hash_of(std::string const& fen)
        -> std::size_t
{
        using state_type = basic_state<V>;                    // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
        return xstd::hash<state_type>()(pdn::read<V>{}(fen)); // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
}

template<class State>
auto collect(State const& s, int depth, std::vector<State>& states)
        -> void
{
        using transition = basic_successor<State::spec>;
        states.push_back(s);
        if (depth == 0) {
                return;
        }
        for (auto const& a : transition::actions(s)) {
                collect(transition::result(s, a), depth - 1, states);
        }
}

auto num_distinct(auto values)
        -> std::size_t
{
        std::ranges::sort(values);
        return values.size() - std::ranges::unique(values).size();
}

// Every two distinct states within a number of plies have distinct hashes.
template<class State>
auto check_distinct(State const& s, int depth)
        -> void
{
        auto states = std::vector<State>();
        collect(s, depth, states);
        auto hashes = std::vector<std::size_t>();
        for (auto const& each : states) {
                hashes.push_back(xstd::hash<State>()(each));
        }
        BOOST_CHECK_EQUAL(num_distinct(hashes), num_distinct(states));
}

BOOST_AUTO_TEST_SUITE(Hash)

BOOST_AUTO_TEST_CASE(EveryPartOfAStateCounts)
{
        constexpr auto const& V = variants::international;
        auto const hash         = hash_of<V>("W:B1,K2:W28,K46");
        BOOST_CHECK_EQUAL(hash_of<V>("W:BK2,1:WK46,28"), hash);
        BOOST_CHECK(hash_of<V>("B:B1,K2:W28,K46") != hash);
        BOOST_CHECK(hash_of<V>("W:B1,2:W28,K46") != hash);
        BOOST_CHECK(hash_of<V>("W:B1,K3:W28,K46") != hash);
        BOOST_CHECK(hash_of<V>("W:B1,K2:W29,K46") != hash);
}

BOOST_AUTO_TEST_CASE(CountedKingMovesCount)
{
        constexpr auto const& V = variants::frisian;
        auto const hash         = hash_of<V>("W:BK43:W28,K46,K5");
        BOOST_CHECK(hash_of<V>("W:BK43:W28,K46^1,K5") != hash);
        BOOST_CHECK(hash_of<V>("W:BK43:W28,K46^1,K5") != hash_of<V>("W:BK43:W28,K46^2,K5"));
        BOOST_CHECK(hash_of<V>("W:BK43:W28,K46^1,K5") != hash_of<V>("W:BK43:W28,K46,K5^1"));
}

BOOST_AUTO_TEST_CASE(DistinctStatesHaveDistinctHashes)
{
        constexpr auto plies = 5;
        check_distinct(basic_state<variants::international>::initial(), plies);
        check_distinct(pdn::read<variants::frisian>{}("W:B7,K43:W28,K46"), 3);
}

template<class Position>
auto digest_of_two_pawns()
        -> std::uint64_t
{
        using mask_type   = mask_t<Position>;
        using set_type    = set_t<mask_type>;
        using square_type = square_t<mask_type>;
        using board_type  = Position::board_type;
        auto h            = boost::hash2::xxhash_64();
        boost::hash2::hash_append(h, {}, Position(set_type{square_type(board_type::from_numeric(1))}, set_type{square_type(board_type::from_numeric(50))})); // NOLINT(readability-magic-numbers): the last square
        return h.result();
}

BOOST_AUTO_TEST_CASE(EveryLayoutOfAPositionHashesAlike)
{
        using board_type = basic_board<boards::international>;
        auto const hash  = digest_of_two_pawns<bwk::position<board_type>>();
        BOOST_CHECK_EQUAL(digest_of_two_pawns<bwke::position<board_type>>(), hash);
        BOOST_CHECK_EQUAL(digest_of_two_pawns<c2p2e::position<board_type>>(), hash);
        BOOST_CHECK_EQUAL(digest_of_two_pawns<cp22e::position<board_type>>(), hash);
        BOOST_CHECK_EQUAL(digest_of_two_pawns<wpo::position<board_type>>(), hash);
}

BOOST_AUTO_TEST_CASE(AnyHashAlgorithmAppendsAState)
{
        auto const digest = [](auto const& s) {
                auto h = boost::hash2::fnv1a_64();
                boost::hash2::hash_append(h, {}, s);
                return h.result();
        };
        auto const s = basic_state<variants::international>::initial();
        auto t       = s;
        t.make(nullmove);
        BOOST_CHECK_EQUAL(digest(s), digest(basic_state<variants::international>::initial()));
        BOOST_CHECK(digest(s) != digest(t));
}

BOOST_AUTO_TEST_CASE(AStateHashesAtCompileTime)
{
        auto const digest = [] -> std::uint64_t {
                auto h = boost::hash2::xxhash_64();
                boost::hash2::hash_append(h, {}, basic_state<variants::frisian>::initial());
                return h.result();
        };
        constexpr auto at_compile_time = digest();
        BOOST_CHECK_EQUAL(digest(), at_compile_time);
}

// The search's own hash, on the states of its own table.
BOOST_AUTO_TEST_CASE(EverySquareAndSideToMoveHashesApart)
{
        using hash                 = detail::search::state_hash<basic_state<variants::international>>;
        constexpr auto num_squares = 45;
        auto hashes                = std::vector<std::size_t>();
        for (auto sq = 1; sq <= num_squares; ++sq) {
                for (auto const* const side : {"W", "B"}) {
                        hashes.push_back(hash()(pdn::read<variants::international>{}(std::format("{}:B{}:W", side, sq))));
                }
        }
        std::ranges::sort(hashes);
        BOOST_CHECK_EQUAL(hashes.size(), 2UZ * num_squares);
        BOOST_CHECK(std::ranges::unique(hashes).empty());
}

// The chi-squared statistic of states over a table's sets, within six standard deviations of a random hash's.
BOOST_AUTO_TEST_CASE(SpreadsStatesOverATable)
{
        using state_type          = basic_state<variants::international>;
        using hash                = detail::search::state_hash<state_type>;
        using transition          = basic_successor<variants::international>;
        constexpr auto num_sets   = 1024UZ;
        constexpr auto num_states = num_sets * 16;
        auto states               = std::vector{state_type::initial()};
        for (auto i = 0UZ; states.size() < num_states; ++i) {
                auto const s = states[i];
                for (auto const& a : transition::actions(s)) {
                        states.push_back(transition::result(s, a));
                }
        }
        std::ranges::sort(states);
        auto const repeated = std::ranges::unique(states);
        states.erase(repeated.begin(), repeated.end());

        auto counts = std::vector<double>(num_sets);
        for (auto const& s : states) {
                ++counts[hash()(s) % num_sets];
        }
        auto const expected = static_cast<double>(states.size()) / num_sets;
        auto chi_squared    = 0.0;
        for (auto const n : counts) {
                chi_squared += (n - expected) * (n - expected) / expected;
        }
        constexpr auto degrees_of_freedom = num_sets - 1.0;
        BOOST_CHECK_LT(std::abs(chi_squared - degrees_of_freedom), 6 * std::sqrt(2 * degrees_of_freedom));
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
