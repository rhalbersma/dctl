//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <dctl/core/rules.hpp>      // checkers, czech, frisian, international, italian, killer, pool, russian, spanish, thai, with_halt_behind_king
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE_TEMPLATE
#include <tuple>                    // tuple

namespace {

using namespace dctl::core;

BOOST_AUTO_TEST_SUITE(RulesKiller)

using Variants = std::tuple<
        checkers, czech, frisian, international, italian, pool, russian, spanish, thai>;

BOOST_AUTO_TEST_CASE_TEMPLATE(RuleTraits, T, Variants)
{
        static_assert(killer<T>::spec == with_halt_behind_king(T::spec));
        static_assert(killer<T>::is_halt_behind_king);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
