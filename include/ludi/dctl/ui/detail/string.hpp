//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_UI_DETAIL_STRING_HPP
#define LUDI_DCTL_UI_DETAIL_STRING_HPP

#include <ranges>  // iota
#include <sstream> // stringstream

namespace ludi::dctl {

template<class Board>
struct string
{
        template<class UnaryFunction>
        auto operator()(UnaryFunction fun) const
        {
                std::stringstream sstr;
                for (auto const sq : std::views::iota(0UZ, Board::squares())) {
                        sstr << fun(Board::embedding0(sq));
                }
                return sstr.str();
        }
};

} // namespace ludi::dctl

#endif // LUDI_DCTL_UI_DETAIL_STRING_HPP
