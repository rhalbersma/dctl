//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_ALGO_DETAIL_SEARCH_VARIATION_HPP
#define LUDI_DCTL_ALGO_DETAIL_SEARCH_VARIATION_HPP

#include <boost/container/small_vector.hpp> // small_vector

namespace ludi::dctl::algo::search {

inline constexpr auto max_variation_length = 128UZ;

using Order     = boost::container::small_vector<int, max_variation_length>;
using Variation = boost::container::small_vector<int, max_variation_length>;

inline void update_variation(Variation& line, int move, Variation const& continuation)
{
        line.clear();
        line.push_back(move);
        line.insert(line.begin(), continuation.cbegin(), continuation.cend());
}

} // namespace ludi::dctl::algo::search

#endif // LUDI_DCTL_ALGO_DETAIL_SEARCH_VARIATION_HPP
