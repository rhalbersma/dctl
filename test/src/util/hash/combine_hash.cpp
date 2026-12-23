//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/state/basic_state.hpp>       // basic_state
#include <ludi/dctl/state/hash.hpp>              // IWYU pragma: keep; tag_invoke
#include <ludi/dctl/transition.hpp>              // basic_successor
#include <ludi/dctl/ui/pdn/state.hpp>            // read
#include <ludi/dctl/util/hash/combine_hash.hpp>  // combine_hash
#include <ludi/dctl/variant.hpp>                 // variants
#include <xstd/misc/concepts/hash_algorithm.hpp> // hash_algorithm
#include <xstd/misc/functional/hash.hpp>         // hash
#include <boost/test/unit_test.hpp>              // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_CHECK_LT
#include <algorithm>                             // sort, unique
#include <array>                                 // array
#include <cmath>                                 // abs, sqrt
#include <cstddef>                               // size_t
#include <cstdint>                               // uint64_t
#include <format>                                // format
#include <numeric>                               // iota
#include <vector>                                // vector

namespace {

using ludi::dctl::hash::combine_hash;
using namespace ludi::dctl;

using state_type = basic_state<variants::international>;
using state_hash = xstd::hash<state_type, combine_hash>;

static_assert(xstd::hash_algorithm<combine_hash>);

// Two whole words and five bytes.
constexpr auto message_size = 21UZ;

constexpr auto message = []() -> std::array<unsigned char, message_size> {
        auto bytes = std::array<unsigned char, message_size>();
        std::ranges::iota(bytes, static_cast<unsigned char>(1));
        return bytes;
}();

BOOST_AUTO_TEST_SUITE(CombineHash)

BOOST_AUTO_TEST_CASE(SplittingAMessageKeepsItsHash)
{
        auto whole = combine_hash();
        whole.update(message.data(), message.size());
        auto const hash = whole.result();
        for (auto i = 0UZ; i <= message.size(); ++i) {
                for (auto j = i; j <= message.size(); ++j) {
                        auto h = combine_hash();
                        h.update(message.data(), i);
                        h.update(message.data() + i, j - i);
                        h.update(message.data() + j, message.size() - j);
                        BOOST_CHECK_EQUAL(h.result(), hash);
                }
        }
}

BOOST_AUTO_TEST_CASE(TheLengthOfAMessageCounts)
{
        constexpr auto zeros = std::array<unsigned char, 17>{};
        auto hashes          = std::vector<std::size_t>();
        for (auto n = 0UZ; n <= zeros.size(); ++n) {
                auto h = combine_hash();
                h.update(zeros.data(), n);
                hashes.push_back(h.result());
        }
        std::ranges::sort(hashes);
        BOOST_CHECK(std::ranges::unique(hashes).empty());
}

BOOST_AUTO_TEST_CASE(ASeedCounts)
{
        constexpr auto seed = std::uint64_t{42};
        auto unseeded       = combine_hash();
        auto zero           = combine_hash(0);
        auto seeded         = combine_hash(seed);
        auto keyed          = combine_hash(message.data(), message.size());
        auto const hash     = unseeded.result();
        BOOST_CHECK_EQUAL(zero.result(), hash);
        BOOST_CHECK(seeded.result() != hash);
        BOOST_CHECK(keyed.result() != hash);
}

// Black men stand on every square but those of the row they promote on.
BOOST_AUTO_TEST_CASE(EverySquareAndSideToMoveHashesApart)
{
        constexpr auto num_squares = 45;
        auto hashes                = std::vector<std::size_t>();
        for (auto sq = 1; sq <= num_squares; ++sq) {
                for (auto const* const side : {"W", "B"}) {
                        hashes.push_back(state_hash()(pdn::read<variants::international>{}(std::format("{}:B{}:W", side, sq))));
                }
        }
        std::ranges::sort(hashes);
        BOOST_CHECK_EQUAL(hashes.size(), 2UZ * num_squares);
        BOOST_CHECK(std::ranges::unique(hashes).empty());
}

// The chi-squared statistic of states over a table's sets, within six standard deviations of a random hash's.
BOOST_AUTO_TEST_CASE(SpreadsStatesOverATable)
{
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
                ++counts[state_hash()(s) % num_sets];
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
