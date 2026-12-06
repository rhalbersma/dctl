//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_SPANISH_HPP
#define DCTL_CORE_RULES_SPANISH_HPP

#include <tabula/games/draughts.hpp> // draughts
#include <tuple>                     // make_tuple

namespace dctl::core {
namespace block_adl {

// http://www.fpdamas.pt/downloads/Regras%20Damas%20Cl%C3%A1ssicas%20-%20atualizado.pdf
struct spanish
{
        // 2.1 NOMENCLATURA DO TABULEIRO
        using board = tabula::draughts::spanish;        // 2.1.2, 2.1.5

        static constexpr auto is_long_ranged_king       = true;
        static constexpr auto is_backward_pawn_jump     = false;

        static constexpr auto is_quantity_precedence    = true;
        static constexpr auto is_contents_precedence    = true;

        static constexpr auto precedence = [](auto const& a) {
                return std::make_tuple(
                        a.num_captured_pieces(),
                        a.num_captured_kings()
                );
        };
};

}       // namespace block_adl

using block_adl::spanish;

}       // namespace dctl::core

#endif // DCTL_CORE_RULES_SPANISH_HPP
