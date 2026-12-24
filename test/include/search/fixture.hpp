//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef SEARCH_FIXTURE_HPP
#define SEARCH_FIXTURE_HPP

#include <ludi/dctl/detail/action/ostream.hpp> // str_numeric
#include <ludi/dctl/search.hpp>                // search
#include <ludi/dctl/state.hpp>                 // read
#include <ludi/dctl/transition.hpp>            // basic_successor
#include <ludi/dctl/util/units.hpp>
#include <ludi/tree/search/score.hpp> // win_value
#include <boost/test/unit_test.hpp>   // BOOST_CHECK_EQUAL, BOOST_REQUIRE_MESSAGE, BOOST_TEST_CONTEXT
#include <algorithm>                  // find
#include <cstddef>                    // size_t
#include <ranges>                     // istream, range_value_t
#include <sstream>                    // istringstream
#include <string>                     // string
#include <utility>                    // move
#include <vector>                     // vector

namespace ludi::dctl::search_suite {

// In sets, a cache line each: an endgame with four pieces fills the small table, which the tests that every build runs use.
inline constexpr auto small_table = std::size_t{64_KiB};
inline constexpr auto large_table = std::size_t{16_MiB};

template<class State, std::size_t NumSets = large_table>
class fixture
{
public:
        search<State> m_search;

        // A position, and the plies in which its side to move wins. A line that wins in as many, where one is given, goes into
        // the table before the search, which then has the other actions left to refute.
        struct test
        {
                std::string fen;
                int plies;
                std::string line;

                test(std::string f, int p, std::string l = {})
                        : fen(std::move(f))
                        , plies(p)
                        , line(std::move(l))
                {}
        };

        fixture()
        {
                m_search.resize_hash(NumSets);
        }

        void run(auto const& tests)
        {
                for (auto const& [fen, plies, line] : tests) {
                        m_search.clear_hash();
                        auto const s = pdn::read<State::spec>{}(fen);
                        BOOST_TEST_CONTEXT(fen)
                        {
                                auto const transition  = basic_successor<State::spec>{};
                                auto const first_depth = line.empty() ? 1 : plies;
                                m_search.remember_line(transition, s, read_line(transition, s, line));
                                BOOST_CHECK_EQUAL(m_search.analyze(transition, s, plies, first_depth), ludi::tree::win_value(plies));
                        }
                }
        }

private:
        // The actions of a line, which names each by its first and its last square.
        [[nodiscard]] static auto read_line(auto const& transition, State s, std::string const& line)
        {
                auto actions = std::vector<std::ranges::range_value_t<decltype(transition.actions(s))>>();
                auto words   = std::istringstream(line);
                for (auto const& word : std::views::istream<std::string>(words)) {
                        auto const candidates = transition.actions(s);
                        auto const it         = std::ranges::find(candidates, word, [](auto const& a) { return str_numeric(a); });
                        BOOST_REQUIRE_MESSAGE(it != candidates.end(), word << " is not an action");
                        actions.push_back(*it);
                        s = transition.result(s, *it);
                }
                return actions;
        }
};

} // namespace ludi::dctl::search_suite

#endif // SEARCH_FIXTURE_HPP
