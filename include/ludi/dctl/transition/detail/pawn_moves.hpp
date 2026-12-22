//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_TRANSITION_DETAIL_PAWN_MOVES_HPP
#define LUDI_DCTL_TRANSITION_DETAIL_PAWN_MOVES_HPP

#include <ludi/dctl/board/direction.hpp>               // transform
#include <ludi/dctl/board/mask.hpp>                    // basic_mask
#include <ludi/dctl/state/color.hpp>                   // color, color_
#include <ludi/dctl/transition/detail/orientation.hpp> // oriented
#include <ludi/dctl/transition/detail/pattern.hpp>     // move_dest
#include <ludi/dctl/transition/detail/unroll.hpp>      // any_of, for_each
#include <ludi/dctl/util/type_traits.hpp>              // set_t

namespace ludi::dctl::detail {

template<class...>
class pawn_moves;

template<class Rules, class Board, color Side, class ReverseGenerator>
class pawn_moves<Rules, Board, color_<Side>, ReverseGenerator>
{
        using mask_type = basic_mask<Board>;
        using set_type  = set_t<mask_type>;

        static constexpr auto pawn_move_directions = transform(Rules::pawn_move_directions, oriented<(Side == color::black) != ReverseGenerator::value>);

public:
        [[nodiscard]] static constexpr auto detect(set_type const& pawns, set_type const& empty) noexcept
        {
                return any_of<pawn_move_directions>([&](auto dir) {
                        return not move_dest<Board>(dir, pawns, empty).empty();
                });
        }

        [[nodiscard]] static constexpr auto count(set_type const& pawns, set_type const& empty) noexcept
        {
                auto sum = 0UZ;
                for_each<pawn_move_directions>([&](auto dir) {
                        sum += move_dest<Board>(dir, pawns, empty).size();
                });
                return sum;
        }

        static constexpr auto generate(set_type const& pawns, set_type const& empty, auto& actions) noexcept // NOLINT(bugprone-exception-escape): a move list holds the most moves a position has
        {
                for_each<pawn_move_directions>([&](auto dir) {
                        for (auto const dest_sq : move_dest<Board>(dir, pawns, empty)) {
                                actions.emplace_back(basic_mask<Board>::step(dir, dest_sq, -1), dest_sq, mask_type::promotion(Side).contains(dest_sq));
                        }
                });
        }
};

} // namespace ludi::dctl::detail

#endif // LUDI_DCTL_TRANSITION_DETAIL_PAWN_MOVES_HPP
