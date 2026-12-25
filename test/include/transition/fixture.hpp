//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef CORE_MODEL_FIXTURE_HPP
#define CORE_MODEL_FIXTURE_HPP

#include <ludi/dctl/action.hpp>
#include <ludi/dctl/board.hpp>
#include <ludi/dctl/rules.hpp>
#include <ludi/dctl/state.hpp>
#include <ludi/dctl/transition.hpp>   // basic_successor
#include <ludi/dctl/variant.hpp>      // variant
#include <boost/algorithm/string.hpp> // trim_copy
#include <boost/test/unit_test.hpp>   // BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                  // is_permutation, transform
#include <format>                     // format
#include <functional>                 // cref
#include <string>                     // string
#include <vector>                     // vector

namespace ludi::dctl {

template<variant const& V>
struct Fixture
{
        template<class Range>
        void test(std::string const& fen, Range const& rng)
        {
                auto const state   = pdn::read<V>{}(fen);                // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
                auto const actions = basic_successor<V>::actions(state); // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized

                BOOST_CHECK_EQUAL(actions.size(), rng.size());

                auto const action_str = [](auto const& action) { return std::format("{:n}", action); };
                std::vector<std::string> notations;
                std::ranges::transform(actions, std::back_inserter(notations), std::cref(action_str));

                BOOST_CHECK(
                        std::ranges::is_permutation(
                                rng, notations, [](auto const& lhs, auto const& rhs) {
                                        return boost::algorithm::trim_copy(lhs) ==
                                               boost::algorithm::trim_copy(rhs);
                                }
                        )
                );
        }
};

} // namespace ludi::dctl

#endif // CORE_MODEL_FIXTURE_HPP
