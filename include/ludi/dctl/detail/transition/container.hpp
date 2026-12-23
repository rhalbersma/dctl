//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_TRANSITION_CONTAINER_HPP
#define LUDI_DCTL_DETAIL_TRANSITION_CONTAINER_HPP

#include <boost/container/small_vector.hpp> // small_vector

namespace ludi::dctl {

// The actions a move list holds in place.
inline constexpr auto inplace_actions = 128;

// The most actions known without duplicate captures is 126, which is not a proven maximum: more than 128 spill to the heap.
template<class Action>
using default_container = boost::container::small_vector<Action, inplace_actions>;

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_TRANSITION_CONTAINER_HPP
