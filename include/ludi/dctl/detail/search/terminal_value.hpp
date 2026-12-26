//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_SEARCH_TERMINAL_VALUE_HPP
#define LUDI_DCTL_DETAIL_SEARCH_TERMINAL_VALUE_HPP

#include <ludi/dctl/detail/game/objective.hpp> // objective
#include <ludi/dctl/detail/game/terminal.hpp>  // terminal
#include <ludi/dctl/detail/game/utility.hpp>   // utility
#include <ludi/tree/search/score.hpp>          // loss_value, win_value
#include <optional>                            // nullopt, optional

namespace ludi::dctl {

// The score of a state where play has ended, for the side to move.
template<objective O, class State>
[[nodiscard]] constexpr auto terminal_value(auto const& transition, State const& s)
        -> std::optional<int>
{
        if (auto const t = terminal<O>()(transition, s); t) {
                return utility<O>()(*t, s, s.to_move()) > 0 ? ludi::tree::win_value(0) : ludi::tree::loss_value(0);
        }
        return std::nullopt;
}

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_SEARCH_TERMINAL_VALUE_HPP
