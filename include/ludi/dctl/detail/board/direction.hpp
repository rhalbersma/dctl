//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_BOARD_DIRECTION_HPP
#define LUDI_DCTL_DETAIL_BOARD_DIRECTION_HPP

#include <ludi/geom/compass.hpp>     // compass, compass_points
#include <ludi/geom/compass_set.hpp> // compass_c, compass_set, remove_if, transform
#include <ludi/geom/dihedral.hpp>    // apply, dihedral

namespace ludi::dctl {

// The directions of a chequered board, and sets of them, are ludi-geom's compass points.
using ludi::geom::compass;
using ludi::geom::compass_c;
using ludi::geom::compass_points;
using ludi::geom::compass_set;

// The opposite compass point.
[[nodiscard]] constexpr auto reverse(compass d) noexcept
        -> compass
{
        return ludi::geom::apply(ludi::geom::dihedral::rotate180, d);
}

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_BOARD_DIRECTION_HPP
