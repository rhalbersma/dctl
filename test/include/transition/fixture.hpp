//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef CORE_MODEL_FIXTURE_HPP
#define CORE_MODEL_FIXTURE_HPP

#include <dctl/action.hpp>
#include <dctl/board.hpp>
#include <dctl/rules.hpp> // basic_rules
#include <dctl/state.hpp>
#include <dctl/transition.hpp>        // basic_successor
#include <dctl/variant.hpp>           // variant
#include <boost/algorithm/string.hpp> // trim_copy
#include <boost/test/unit_test.hpp>   // BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                  // is_permutation, transform
#include <functional>                 // cref
#include <string>                     // string
#include <vector>                     // vector

namespace dctl {

template<variant const& V>
struct Fixture
{
        template<class Range>
        void test(std::string const& fen, Range const& rng)
        {
                auto const state   = pdn::read<V>{}(fen);
                auto const actions = basic_successor<V>::generate(state);

                BOOST_CHECK_EQUAL(actions.size(), rng.size());

                auto const action_str = [](auto const& action) { return str_numeric(action); };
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

} // namespace dctl

#endif // CORE_MODEL_FIXTURE_HPP
