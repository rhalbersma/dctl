//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <dctl/core.hpp>             // basic_board, basic_state, drop_duplicates_gen, international
#include <tabula/games/draughts.hpp> // international

auto main() -> int
{
        using namespace dctl::core;
        auto const state = basic_state<international, basic_board<tabula::draughts::international>>::initial();
        // Each side opens international draughts with nine moves.
        return drop_duplicates_gen.count(state) == 9 ? 0 : 1;
}
