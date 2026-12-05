#pragma once

//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <dctl/core/board.hpp>
#include <tabula/games/draughts.hpp>
#include <boost/mpl/transform.hpp>
#include <boost/mpl/vector.hpp>

namespace dctl::core {

using Sequence = boost::mpl::vector
<
        tabula::draughts::nano,
        tabula::draughts::micro,
        tabula::draughts::checkers,
        tabula::draughts::italian,
        tabula::draughts::spantsiretti,
        tabula::basic_draughts<10, 9>,
        tabula::basic_draughts<11, 9>,
        tabula::draughts::international,
        tabula::draughts::frisian,
        tabula::draughts::ktar<10, 11>,
        tabula::draughts::ktar<10, 12>,
        tabula::basic_draughts<12, 10>,
        tabula::draughts::canadian,
        tabula::draughts::sri_lankan,
        tabula::draughts::dumm,
        tabula::basic_draughts<19, 10>
>;

template<class T>
struct wrap_board
{
    using type = basic_board<T>;
};

using BoardSequence = typename boost::mpl::transform<
        Sequence,
        wrap_board<boost::mpl::_1>
>::type;

}       // namespace dctl::core
