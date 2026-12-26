//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_UI_HUB_GAME_HPP
#define LUDI_DCTL_DETAIL_UI_HUB_GAME_HPP

#include <ludi/dctl/detail/game/draws.hpp>     // draw_sets, draws, with_repetitions, without_endgames
#include <ludi/dctl/detail/game/objective.hpp> // objective, objectives
#include <ludi/dctl/detail/variant.hpp>        // variants
#include <concepts>                            // convertible_to
#include <string_view>                         // string_view

namespace ludi::dctl::hub {

// A variant that is played for an objective and with certain draws, under the one name that the protocol has for all of it.
template<class T>
concept game = requires {
        { T::name } -> std::convertible_to<std::string_view>;
        { T::variant } -> std::convertible_to<dctl::variant>;
        { T::objective } -> std::convertible_to<dctl::objective>;
        { T::draws } -> std::convertible_to<dctl::draws>;
};

namespace games {

// The protocol's own. It does not say when they are drawn. Where the rulebook leaves something open, neither side should be
// able to go on forever.

struct normal
{
        static constexpr auto name           = std::string_view("normal");
        static constexpr auto const& variant = variants::international;
        static constexpr auto objective      = objectives::standard;
        static constexpr auto draws          = draw_sets::international;
};

// Two kings win against one, yet may need 29 moves for it, so the limits on international endgames do not fit.
struct killer
{
        static constexpr auto name           = std::string_view("killer");
        static constexpr auto const& variant = variants::killer;
        static constexpr auto objective      = objectives::standard;
        static constexpr auto draws          = without_endgames(draw_sets::international);
};

struct breakthrough
{
        static constexpr auto name           = std::string_view("bt");
        static constexpr auto const& variant = variants::international;
        static constexpr auto objective      = objectives::breakthrough;
        static constexpr auto draws          = without_endgames(draw_sets::international);
};

struct frisian
{
        static constexpr auto name           = std::string_view("frisian");
        static constexpr auto const& variant = variants::frisian;
        static constexpr auto objective      = objectives::standard;
        static constexpr auto draws          = with_repetitions(draw_sets::frisian, 3);
};

struct losing
{
        static constexpr auto name           = std::string_view("losing");
        static constexpr auto const& variant = variants::international;
        static constexpr auto objective      = objectives::giveaway;
        static constexpr auto draws          = without_endgames(draw_sets::international);
};

} // namespace games
} // namespace ludi::dctl::hub

#endif // LUDI_DCTL_DETAIL_UI_HUB_GAME_HPP
