//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_ALGO_SEARCH_VARIATION_HPP
#define DCTL_ALGO_SEARCH_VARIATION_HPP

#include <boost/container/small_vector.hpp>     // small_vector

namespace dctl::algo {
namespace search {

using Order = boost::container::small_vector<int, 128>;
using Variation = boost::container::small_vector<int, 128>;

inline void update_variation(Variation& line, int move, Variation const& continuation)
{
        line.clear();
        line.push_back(move);
        line.insert(line.begin(), continuation.cbegin(), continuation.cend());
}

}       // namespace search
}       // namespace dctl::algo

#endif // DCTL_ALGO_SEARCH_VARIATION_HPP
