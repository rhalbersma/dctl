//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_UTIL_TYPE_TRAITS_HPP
#define DCTL_UTIL_TYPE_TRAITS_HPP

#include <type_traits> // integral_constant

namespace dctl::core {

template<class T> using   action_t = typename T::  action_type;
template<class T> using    board_t = typename T::   board_type;
template<class T> using    index_t = typename T::   index_type;
template<class T> using     mask_t = typename T::    mask_type;
template<class T> using position_t = typename T::position_type;
template<class T> using    rules_t = typename T::   rules_type;
template<class T> using      set_t = typename T::     set_type;
template<class T> using   square_t = typename T::  square_type;
template<class T> using    state_t = typename T::   state_type;
template<class T> using    value_t = typename T::   value_type;

template<class T, class U>
inline constexpr auto is_integral_constant_v = false;

template<class U, U N>
inline constexpr auto is_integral_constant_v<std::integral_constant<U, N>, U> = true;

}       // namespace dctl::core

#endif // DCTL_UTIL_TYPE_TRAITS_HPP
