//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_TRANSITION_UNROLL_HPP
#define LUDI_DCTL_DETAIL_TRANSITION_UNROLL_HPP

#include <ludi/dctl/detail/board/direction.hpp> // direction_c, direction_set
#include <cstddef>                              // size_t
#include <type_traits>                          // common_type_t, is_same_v
#include <utility>                              // index_sequence, make_index_sequence

// Inlined, an unrolled loop keeps each direction a constant: called out of line, GCC 15 runs perft up to 20% slower.
#if defined(_MSC_VER) && !defined(__clang__)
#define LUDI_DCTL_ALWAYS_INLINE [[msvc::forceinline]]
#else
#define LUDI_DCTL_ALWAYS_INLINE [[gnu::always_inline]]
#endif

namespace ludi::dctl::detail {

template<direction_set Dirs, std::size_t... N>
LUDI_DCTL_ALWAYS_INLINE constexpr auto for_each(auto& fun, std::index_sequence<N...>)
        -> void
{
        (fun(direction_c<Dirs[N]>{}), ...);
}

// Calls a function once per direction of a constant set, handing each as a constant.
template<direction_set Dirs>
LUDI_DCTL_ALWAYS_INLINE constexpr auto for_each(auto fun)
        -> void
{
        for_each<Dirs>(fun, std::make_index_sequence<Dirs.size()>{});
}

template<direction_set Dirs, std::size_t... N>
LUDI_DCTL_ALWAYS_INLINE [[nodiscard]] constexpr auto any_of(auto& pred, std::index_sequence<N...>)
        -> bool
{
        return (false or ... or pred(direction_c<Dirs[N]>{}));
}

// Whether a predicate holds for some direction of a constant set, stopping at the first that does.
template<direction_set Dirs>
LUDI_DCTL_ALWAYS_INLINE [[nodiscard]] constexpr auto any_of(auto pred)
        -> bool
{
        return any_of<Dirs>(pred, std::make_index_sequence<Dirs.size()>{});
}

template<direction_set Dirs, std::size_t... N>
LUDI_DCTL_ALWAYS_INLINE [[nodiscard]] constexpr auto any_of_all(auto& pred, std::index_sequence<N...>)
{
        using answer = std::common_type_t<decltype(pred(direction_c<Dirs[N]>{}))...>;
        if constexpr (std::is_same_v<answer, bool>) {
                // Each predicate runs before the or that would skip it.
                auto result = false;
                ((result = pred(direction_c<Dirs[N]>{}) or result), ...);
                return result;
        } else {
                return static_cast<answer>((... | pred(direction_c<Dirs[N]>{})));
        }
}

// Every direction's answer folded with |, without short-circuit: a union where the answers are sets.
template<direction_set Dirs>
LUDI_DCTL_ALWAYS_INLINE [[nodiscard]] constexpr auto any_of_all(auto pred)
{
        return any_of_all<Dirs>(pred, std::make_index_sequence<Dirs.size()>{});
}

} // namespace ludi::dctl::detail

#endif // LUDI_DCTL_DETAIL_TRANSITION_UNROLL_HPP
