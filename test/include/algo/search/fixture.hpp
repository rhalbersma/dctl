//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef ALGO_SEARCH_FIXTURE_HPP
#define ALGO_SEARCH_FIXTURE_HPP

#include <ludi/dctl/algo/search/objective.hpp>
#include <ludi/dctl/algo/search/root.hpp>
#include <ludi/dctl/state.hpp>
#include <ludi/dctl/transition.hpp>
#include <ludi/dctl/util/type_traits.hpp>
#include <ludi/dctl/util/units.hpp>
#include <boost/test/unit_test.hpp> // BOOST_CHECK_EQUAL
#include <string>                   // string
#include <utility>                  // pair

namespace ludi::dctl::algo {
namespace search {

template<class State, class Objective>
class Fixture
{
public:
        Root<State, Objective> root_;

public:
        ~Fixture()
        {
                root_.resize_hash(64_KiB);
        }

        Fixture()
        {
                root_.resize_hash(64_MiB);
        }

        using Test = std::pair<std::string, int>;

        template<class Range>
        void run(Range const& tests)
        {
                for (auto const& t : tests) {
                        root_.clear_hash();
                        auto const position = pdn::read<State::spec>{}(t.first);
                        auto const value    = root_.analyze(basic_successor<State::spec>{}, position, t.second);
                        BOOST_WARN_EQUAL(win_value(t.second), value);
                }
        }
};

using DefaultObjective = basic_objective<objective{}>;

} // namespace search
} // namespace ludi::dctl::algo

#endif // ALGO_SEARCH_FIXTURE_HPP
