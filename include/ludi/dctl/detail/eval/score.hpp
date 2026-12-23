//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_EVAL_SCORE_HPP
#define LUDI_DCTL_DETAIL_EVAL_SCORE_HPP

#include <ludi/dctl/detail/eval/delta.hpp>
#include <ludi/dctl/detail/eval/feature.hpp>
#include <ludi/dctl/detail/state/color.hpp>
#include <iomanip>
#include <iostream>
#include <string>

namespace ludi::dctl::eval {

constexpr auto score(auto const& s)
{
        return s.to_move() == color::black ? Delta<black_>::value(s) : Delta<white_>::value(s);
}

[[maybe_unused]] constexpr auto print_break_down(auto const& s)
{
        constexpr auto width       = 6;
        constexpr auto rule_length = 26UZ;
        std::cout << "Term    " << " BLACK" << " WHITE" << " DELTA" << '\n';
        std::cout << std::string(rule_length, '-');
        std::cout << '\n';
        std::cout << "Action  " << std::setw(width) << Feature<black_>::material(s) << std::setw(width) << Feature<white_>::material(s) << std::setw(width) << Delta<black_>::material(s) << '\n';
        std::cout << "Tempo   " << std::setw(width) << Feature<black_>::tempo(s) << std::setw(width) << Feature<white_>::tempo(s) << std::setw(width) << Delta<black_>::tempo(s) << '\n';
        std::cout << "Center  " << std::setw(width) << Feature<black_>::center(s) << std::setw(width) << Feature<white_>::center(s) << std::setw(width) << Delta<black_>::center(s) << '\n';
        std::cout << "Balance " << std::setw(width) << Feature<black_>::balance(s) << std::setw(width) << Feature<white_>::balance(s) << std::setw(width) << Delta<black_>::balance(s) << '\n';
        std::cout << "Mobility" << std::setw(width) << Feature<black_>::mobility(s) << std::setw(width) << Feature<white_>::mobility(s) << std::setw(width) << Delta<black_>::mobility(s) << '\n';
        std::cout << std::string(rule_length, '-');
        std::cout << '\n';
        std::cout << "Evaluate" << std::setw(width) << Feature<black_>::value(s) << std::setw(width) << Feature<white_>::value(s) << std::setw(width) << Delta<black_>::value(s) << '\n';
        std::cout << '\n';
}

} // namespace ludi::dctl::eval

#endif // LUDI_DCTL_DETAIL_EVAL_SCORE_HPP
