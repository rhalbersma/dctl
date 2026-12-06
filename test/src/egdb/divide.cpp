//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <core/variants.hpp> // test_variants
#include <dctl/core.hpp>
#include <dctl/egdb/divide.hpp>
#include <dctl/util/type_traits.hpp> // position_t
#include <cstdlib>                   // EXIT_FAILURE
#include <exception>                 // exception
#include <iostream>                  // cerr

using namespace dctl::core;
using namespace dctl::egdb;

using state_type = basic_state<test_variants::international_06x06>;

auto main() -> int
{
        try {
                constexpr auto max_pieces_per_side = 6UZ;
                dependencies<position_t<state_type>> db(max_pieces_per_side, max_pieces_per_side);
                db.print_vertices();
                db.print_edges();
                db.sort();
        } catch (std::exception const& e) {
                std::cerr << e.what() << '\n';
                return EXIT_FAILURE;
        }
}
