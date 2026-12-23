//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl.hpp>
#include <version> // __cpp_lib_constexpr_vector

using namespace ludi::dctl::algo;
using namespace ludi::dctl;

auto main() -> int
{
        /*
        #ifdef __cpp_lib_constexpr_vector
          static_assert(
            ludi::tree::perft(                                         // perft with bulk-counting
              basic_successor<variants::international>{},         // no duplicate captures
              basic_state<variants::international>::initial(),     // the starting position in International Draughts
              7                                                    // depth = 7
            ) == 1'049'442
          );
        #endif
        */
}
