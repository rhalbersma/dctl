//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl.hpp> // basic_board, basic_state, international, basic_successor

auto main() -> int
{
        using namespace ludi::dctl;
        auto const state = basic_state<variants::international>::initial();
        // Each side opens international draughts with nine moves.
        return basic_successor<variants::international>::size(state) == 9 ? 0 : 1;
}
