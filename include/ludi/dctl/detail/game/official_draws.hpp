//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_GAME_OFFICIAL_DRAWS_HPP
#define LUDI_DCTL_DETAIL_GAME_OFFICIAL_DRAWS_HPP

#include <ludi/dctl/detail/game/draws.hpp>     // draw_sets, draws
#include <ludi/dctl/detail/game/objective.hpp> // objective, objectives
#include <ludi/dctl/detail/variant.hpp>        // variant, variants
#include <optional>                            // nullopt, optional

namespace ludi::dctl {

// The draws in the rulebook of a game, or nullopt where we know of none: whoever plays that game has to say what they are.
[[nodiscard]] constexpr auto official_draws(variant const& v, objective const& o) noexcept
        -> std::optional<draws>
{
        if (o == objectives::standard) {
                if (v == variants::international) {
                        return draw_sets::international;
                }
                if (v == variants::frisian) {
                        return draw_sets::frisian;
                }
                if (v == variants::checkers) {
                        return draw_sets::checkers;
                }
                if (v == variants::italian) {
                        return draw_sets::italian;
                }
                if (v == variants::czech) {
                        return draw_sets::czech;
                }
                if (v == variants::russian) {
                        return draw_sets::russian;
                }
                if (v == variants::brazilian) {
                        return draw_sets::brazilian;
                }
                if (v == variants::spanish) {
                        return draw_sets::spanish;
                }
                if (v == variants::pool) {
                        return draw_sets::pool;
                }
        }
        return std::nullopt;
}

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_GAME_OFFICIAL_DRAWS_HPP
