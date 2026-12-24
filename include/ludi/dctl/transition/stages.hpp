//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_TRANSITION_STAGES_HPP
#define LUDI_DCTL_TRANSITION_STAGES_HPP

#include <ludi/dctl/detail/rules/type_traits.hpp>      // drop_duplicates_tag
#include <ludi/dctl/detail/state/color.hpp>            // black_, white_
#include <ludi/dctl/detail/transition/jumps.hpp>       // jumps
#include <ludi/dctl/detail/transition/moves.hpp>       // move_stage, moves
#include <ludi/dctl/detail/variant.hpp>                // variant
#include <ludi/dctl/transition/detail/basic_stage.hpp> // basic_stage
#include <type_traits>                                 // false_type

namespace ludi::dctl {

// The actions of a basic_successor in four stages, each a transition of its own. The jumps come first: only a state
// without any may go on to the other stages, which do not look for them.
template<variant const& V, class DuplicatesPolicy = drop_duplicates_tag>
using basic_jumps = detail::basic_stage<V, detail::jumps<black_, DuplicatesPolicy>, detail::jumps<white_, DuplicatesPolicy>>;

template<variant const& V>
using basic_promotions = detail::basic_stage<V, detail::moves<black_, std::false_type, detail::move_stage::promotions>, detail::moves<white_, std::false_type, detail::move_stage::promotions>>;

// The pawn moves that do not promote.
template<variant const& V>
using basic_pawn_moves = detail::basic_stage<V, detail::moves<black_, std::false_type, detail::move_stage::pawn_moves>, detail::moves<white_, std::false_type, detail::move_stage::pawn_moves>>;

template<variant const& V>
using basic_king_moves = detail::basic_stage<V, detail::moves<black_, std::false_type, detail::move_stage::king_moves>, detail::moves<white_, std::false_type, detail::move_stage::king_moves>>;

} // namespace ludi::dctl

#endif // LUDI_DCTL_TRANSITION_STAGES_HPP
