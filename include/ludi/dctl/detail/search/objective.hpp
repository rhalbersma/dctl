//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_SEARCH_OBJECTIVE_HPP
#define LUDI_DCTL_DETAIL_SEARCH_OBJECTIVE_HPP

#include <ludi/dctl/detail/state/piece.hpp> // king_c
#include <ludi/tree/search/score.hpp>       // loss_value, win_value
#include <cstdint>                          // uint8_t
#include <optional>                         // nullopt, optional

namespace ludi::dctl {

enum class goal : std::uint8_t
{
        no_actions_left, // the first side to run out of moves loses
        kingscourt,      // the first side to get a king wins
};

struct search_objective
{
        dctl::goal goal = goal::no_actions_left;
        bool is_misere  = false; // whoever reaches the goal loses instead

        [[nodiscard]] friend auto operator==(search_objective const&, search_objective const&) -> bool = default;
};

// The score of a state where play has ended, for the side to move.
template<search_objective O, class State>
[[nodiscard]] constexpr auto terminal_value(auto const& transition, State const& s)
        -> std::optional<int>
{
        auto const is_terminal = [&] -> bool {
                if constexpr (O.goal == goal::kingscourt) {
                        return transition.empty(s) or s.num_pieces(s.to_move(), king_c) < s.num_pieces(not s.to_move(), king_c);
                } else {
                        return transition.empty(s);
                }
        };
        if (not is_terminal()) {
                return std::nullopt;
        }
        return O.is_misere ? ludi::tree::win_value(0) : ludi::tree::loss_value(0);
}

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_SEARCH_OBJECTIVE_HPP
