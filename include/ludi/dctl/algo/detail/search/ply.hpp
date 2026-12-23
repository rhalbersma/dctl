//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_ALGO_DETAIL_SEARCH_PLY_HPP
#define LUDI_DCTL_ALGO_DETAIL_SEARCH_PLY_HPP

#include <cstdint> // uint8_t

namespace ludi::dctl::algo::search {

using PlyCount = uint8_t;

enum : PlyCount
{
        AVG_MOVES = 16,
};

enum : PlyCount
{
        MAX_MOVES = 128,
};

enum : PlyCount
{
        MAX_PLY = 255,
};

enum : PlyCount
{
        MAX_MATE_MOVES = 255,
};

} // namespace ludi::dctl::algo::search

#endif // LUDI_DCTL_ALGO_DETAIL_SEARCH_PLY_HPP
