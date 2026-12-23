//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_ALGO_DETAIL_SEARCH_BOUND_HPP
#define LUDI_DCTL_ALGO_DETAIL_SEARCH_BOUND_HPP

#include <cstdint>   // uint8_t
#include <sstream>   // stringstream
#include <stdexcept> // invalid_argument
#include <string>    // string

namespace ludi::dctl::algo {

struct Bound
{
        enum : std::uint8_t
        {
                lower = 1,
                upper = 2,
                exact = lower ^ upper,
        };

        static auto type(int value, int alpha, int beta)
        {
                return value >= beta ? lower : value <= alpha ? upper
                                                              : exact;
        }

        static auto print(unsigned bound) -> std::string
        {
                std::stringstream sstr;
                switch (bound) {
                        case lower:
                                sstr << ">=";
                                break;
                        case upper:
                                sstr << "<=";
                                break;
                        case exact:
                                sstr << "==";
                                break;
                        default:
                                throw std::invalid_argument("Search bound must be >=, <= or ==");
                }
                return sstr.str();
        }
};

} // namespace ludi::dctl::algo

#endif // LUDI_DCTL_ALGO_DETAIL_SEARCH_BOUND_HPP
