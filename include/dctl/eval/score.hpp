//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_EVAL_SCORE_HPP
#define DCTL_EVAL_SCORE_HPP

#include <dctl/core/state/color.hpp>
#include <dctl/eval/delta.hpp>
#include <dctl/eval/feature.hpp>
#include <iomanip>
#include <iostream>
#include <string>

namespace dctl::eval {

constexpr auto score(auto const& s)
{
        return s.to_move() == core::color::black ?
                Delta<core::black_>::value(s) :
                Delta<core::white_>::value(s)
        ;
}

[[maybe_unused]] constexpr auto print_break_down(auto const& s)
{
        constexpr auto width       = 6;
        constexpr auto rule_length = 26UZ;
        std::cout << "Term    " << " BLACK"                                                                         << " WHITE"                                         << " DELTA"                                                      << '\n';
        std::cout << std::string(rule_length, '-');
        std::cout<< '\n';
        std::cout << "Action  " << std::setw(width) << Feature<core::black_>::material(s) << std::setw(width) << Feature<core::white_>::material(s) << std::setw(width) << Delta<core::black_>::material(s) << '\n';
        std::cout << "Tempo   " << std::setw(width) << Feature<core::black_>::tempo(s)    << std::setw(width) << Feature<core::white_>::tempo(s)    << std::setw(width) << Delta<core::black_>::tempo(s)    << '\n';
        std::cout << "Center  " << std::setw(width) << Feature<core::black_>::center(s)   << std::setw(width) << Feature<core::white_>::center(s)   << std::setw(width) << Delta<core::black_>::center(s)   << '\n';
        std::cout << "Balance " << std::setw(width) << Feature<core::black_>::balance(s)  << std::setw(width) << Feature<core::white_>::balance(s)  << std::setw(width) << Delta<core::black_>::balance(s)  << '\n';
        std::cout << "Mobility" << std::setw(width) << Feature<core::black_>::mobility(s) << std::setw(width) << Feature<core::white_>::mobility(s) << std::setw(width) << Delta<core::black_>::mobility(s) << '\n';
        std::cout << std::string(rule_length, '-');
        std::cout<< '\n';
        std::cout << "Evaluate" << std::setw(width) << Feature<core::black_>::value(s)    << std::setw(width) << Feature<core::white_>::value(s)    << std::setw(width) << Delta<core::black_>::value(s) << '\n';
        std::cout<< '\n';
}

}       // namespace dctl::eval

#endif // DCTL_EVAL_SCORE_HPP
