//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_EVAL_SCORE_HPP
#define LUDI_DCTL_DETAIL_EVAL_SCORE_HPP

#include <ludi/dctl/detail/eval/delta.hpp>
#include <ludi/dctl/detail/eval/feature.hpp>
#include <ludi/dctl/detail/game/objective.hpp> // objective, objectives
#include <ludi/dctl/detail/state/color.hpp>
#include <print>       // println
#include <string_view> // string_view

namespace ludi::dctl::eval {

// What a state is worth to the side to move, in a game that is played for an objective.
template<objective O = objectives::standard>
constexpr auto score(auto const& s)
{
        return s.to_move() == color::black ? Delta<black_>::template value<O>(s) : Delta<white_>::template value<O>(s);
}

[[maybe_unused]] constexpr auto print_break_down(auto const& s)
{
        auto const row = [](std::string_view term, auto black, auto white, auto delta) -> void {
                std::println("{:8}{:>6}{:>6}{:>6}", term, black, white, delta);
        };
        constexpr auto rule = "--------------------------";
        row("Term", "BLACK", "WHITE", "DELTA");
        std::println("{}", rule);
        row("Action", Feature<black_>::material(s), Feature<white_>::material(s), Delta<black_>::material(s));
        row("Tempo", Feature<black_>::tempo(s), Feature<white_>::tempo(s), Delta<black_>::tempo(s));
        row("Center", Feature<black_>::center(s), Feature<white_>::center(s), Delta<black_>::center(s));
        row("Balance", Feature<black_>::balance(s), Feature<white_>::balance(s), Delta<black_>::balance(s));
        row("Mobility", Feature<black_>::mobility(s), Feature<white_>::mobility(s), Delta<black_>::mobility(s));
        std::println("{}", rule);
        row("Evaluate", Feature<black_>::value(s), Feature<white_>::value(s), Delta<black_>::value(s));
        std::println("");
}

} // namespace ludi::dctl::eval

#endif // LUDI_DCTL_DETAIL_EVAL_SCORE_HPP
