//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef PERFT_FIXTURE_HPP
#define PERFT_FIXTURE_HPP

#include <ludi/tree/algorithm/perft.hpp> // perft_depths
#include <boost/test/unit_test.hpp>      // BOOST_CHECK_EQUAL_COLLECTIONS
#include <cstddef>                       // size_t
#include <ranges>                        // iota, size

namespace ludi::dctl::perft_suite {

// The published counts of a state, from the first depth onwards.
void check(auto const& transition, auto const& state, auto const& expected, std::size_t first_depth = 1)
{
        auto const leaves = ludi::tree::perft_depths(transition, state, std::views::iota(first_depth, first_depth + std::ranges::size(expected)));
        BOOST_CHECK_EQUAL_COLLECTIONS(leaves.begin(), leaves.end(), expected.begin(), expected.end());
}

} // namespace ludi::dctl::perft_suite

#endif // PERFT_FIXTURE_HPP
