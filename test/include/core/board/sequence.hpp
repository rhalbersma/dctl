//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef CORE_BOARD_SEQUENCE_HPP
#define CORE_BOARD_SEQUENCE_HPP

#include <dctl/core/board.hpp>
#include <tabula/games/draughts.hpp>
#include <tuple>                        // tuple

namespace dctl::core {

using Sequence = std::tuple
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

template<class Tuple>
struct to_boards;

template<class... Grids>
struct to_boards<std::tuple<Grids...>>
{
        using type = std::tuple<basic_board<Grids>...>;
};

using BoardSequence = typename to_boards<Sequence>::type;

}       // namespace dctl::core

#endif // CORE_BOARD_SEQUENCE_HPP
