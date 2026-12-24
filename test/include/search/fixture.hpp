//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef SEARCH_FIXTURE_HPP
#define SEARCH_FIXTURE_HPP

#include <ludi/dctl/search.hpp>     // search
#include <ludi/dctl/state.hpp>      // read
#include <ludi/dctl/transition.hpp> // basic_successor
#include <ludi/dctl/util/units.hpp>
#include <ludi/tree/search/score.hpp> // win_value
#include <boost/test/unit_test.hpp>   // BOOST_TEST_CONTEXT, BOOST_CHECK_EQUAL
#include <string>                     // string
#include <utility>                    // pair

namespace ludi::dctl::search_suite {

template<class State>
class fixture
{
public:
        search<State> m_search;

        // A position, and the plies in which its side to move wins.
        using test = std::pair<std::string, int>;

        fixture()
        {
                m_search.resize_hash(1_MiB);
        }

        void run(auto const& tests)
        {
                for (auto const& [fen, plies] : tests) {
                        m_search.clear_hash();
                        auto const s = pdn::read<State::spec>{}(fen);
                        BOOST_TEST_CONTEXT(fen)
                        {
                                BOOST_CHECK_EQUAL(m_search.analyze(basic_successor<State::spec>{}, s, plies), ludi::tree::win_value(plies));
                        }
                }
        }
};

} // namespace ludi::dctl::search_suite

#endif // SEARCH_FIXTURE_HPP
