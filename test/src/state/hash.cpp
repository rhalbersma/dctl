//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/state/basic_state.hpp> // basic_state, nullmove
#include <ludi/dctl/state/hash.hpp>        // hash
#include <ludi/dctl/transition.hpp>        // basic_successor
#include <ludi/dctl/ui/pdn/state.hpp>      // read
#include <ludi/dctl/variant.hpp>           // variants
#include <boost/hash2/fnv1a.hpp>           // fnv1a_64
#include <boost/hash2/hash_append.hpp>     // hash_append
#include <boost/test/unit_test.hpp>        // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                       // sort, unique
#include <cstddef>                         // size_t
#include <functional>                      // hash
#include <string>                          // string
#include <vector>                          // vector

namespace {

using namespace ludi::dctl;

template<variant const& V>
auto hash_of(std::string const& fen)
        -> std::size_t
{
        using state_type = basic_state<V>;                   // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
        return std::hash<state_type>()(pdn::read<V>{}(fen)); // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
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
                hashes.push_back(std::hash<State>()(each));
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
        check_distinct(basic_state<variants::international>::initial(), 5);
        check_distinct(pdn::read<variants::frisian>{}("W:B7,K43:W28,K46"), 3);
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

BOOST_AUTO_TEST_SUITE_END()

} // namespace
