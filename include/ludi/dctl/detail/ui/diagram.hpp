//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_UI_DIAGRAM_HPP
#define LUDI_DCTL_DETAIL_UI_DIAGRAM_HPP

#include <iomanip> // setw
#include <sstream> // stringstream
#include <string>  // string

namespace ludi::dctl {

template<class Board>
struct diagram
{
        template<class UnaryFunction>
        auto operator()(UnaryFunction fun) const
        {
                std::stringstream sstr;
                for (auto r = Board::height - 1; r >= 0; --r) {
                        for (auto f = 0; f < Board::width; ++f) {
                                if (auto const square = typename Board::square_type{.file = f, .rank = r}; Board::is_valid(square)) {
                                        sstr << std::setw(2) << fun(typename Board::index_type(square));
                                } else {
                                        sstr << std::string(2, ' ');
                                }
                        }
                        sstr << '\n';
                }
                return sstr.str();
        }
};

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_UI_DIAGRAM_HPP
