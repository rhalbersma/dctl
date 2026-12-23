//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_UI_DIAGRAM_HPP
#define LUDI_DCTL_DETAIL_UI_DIAGRAM_HPP

#include <ludi/dctl/detail/board/mask.hpp>       // basic_mask
#include <ludi/dctl/detail/util/type_traits.hpp> // index_t
#include <ludi/geom/square.hpp>                  // square
#include <iomanip>                               // setw
#include <sstream>                               // stringstream
#include <string>                                // string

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
                                if (auto const square = ludi::geom::square{.file = f, .rank = r}; Board::is_valid(square)) {
                                        sstr << std::setw(2) << fun(index_t<basic_mask<Board>>(square));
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
