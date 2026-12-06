//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_MODEL_DETAIL_INDEX_OF_HPP
#define DCTL_CORE_MODEL_DETAIL_INDEX_OF_HPP

#include <algorithm>                            // find
#include <array>                                // array
#include <cstddef>                              // size_t
#include <tuple>                                // tuple
#include <type_traits>                          // is_same_v

namespace dctl::core {

// The position of a direction in a tuple of directions, which indexes the tables built over that tuple.
template<class Direction, class... Directions>
[[nodiscard]] constexpr auto index_of(std::tuple<Directions...>) noexcept
        -> std::size_t
{
        constexpr auto is_same = std::array<bool, sizeof...(Directions)>{ std::is_same_v<Direction, Directions>... };
        constexpr auto index = static_cast<std::size_t>(std::ranges::find(is_same, true) - is_same.begin());
        static_assert(index < sizeof...(Directions));
        return index;
}

}       // namespace dctl::core

#endif // DCTL_CORE_MODEL_DETAIL_INDEX_OF_HPP
