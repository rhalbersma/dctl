//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_UI_DETAIL_STRING_HPP
#define LUDI_DCTL_UI_DETAIL_STRING_HPP

#include <ludi/dctl/detail/board/mask.hpp>       // basic_mask
#include <ludi/dctl/detail/util/type_traits.hpp> // index_t
#include <ludi/geom/labels.hpp>                  // from_numeric
#include <ranges>                                // iota
#include <sstream>                               // stringstream

namespace ludi::dctl {

template<class Board>
struct string
{
        template<class UnaryFunction>
        auto operator()(UnaryFunction fun) const
        {
                std::stringstream sstr;
                for (auto const n : std::views::iota(1UZ, Board::squares() + 1)) {
                        sstr << fun(index_t<basic_mask<Board>>(ludi::geom::from_numeric(Board::spec, n)));
                }
                return sstr.str();
        }
};

} // namespace ludi::dctl

#endif // LUDI_DCTL_UI_DETAIL_STRING_HPP
