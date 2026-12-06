//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_MODEL_CONTAINER_HPP
#define DCTL_CORE_MODEL_CONTAINER_HPP

#include <boost/container/small_vector.hpp>     // small_vector

namespace dctl::core {

// One action per square in place: a position with more spills to the heap, which a regular game rarely reaches.
template<class Action>
using default_container = boost::container::small_vector<Action, Action::board_type::squares()>;

}       // namespace dctl::core

#endif // DCTL_CORE_MODEL_CONTAINER_HPP
