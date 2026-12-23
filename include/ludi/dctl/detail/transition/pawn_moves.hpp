//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_TRANSITION_PAWN_MOVES_HPP
#define LUDI_DCTL_DETAIL_TRANSITION_PAWN_MOVES_HPP

#include <ludi/dctl/detail/board/direction.hpp>        // transform
#include <ludi/dctl/detail/board/mask.hpp>             // basic_mask
#include <ludi/dctl/detail/state/color.hpp>            // color, color_
#include <ludi/dctl/detail/transition/orientation.hpp> // oriented
#include <ludi/geom/fold.hpp>                          // any_of, fold_or, for_each
#include <ludi/dctl/detail/util/type_traits.hpp>       // set_t
#include <ludi/geom/bit_board.hpp>                     // step
#include <ludi/geom/step.hpp>                          // step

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
                return ludi::geom::any_of<pawn_move_directions>([&](auto dir) {
                        return not(ludi::geom::step<dir()>(pawns) & empty).empty();
                });
        }

        [[nodiscard]] static constexpr auto count(set_type const& pawns, set_type const& empty) noexcept
        {
                auto sum = 0UZ;
                ludi::geom::for_each<pawn_move_directions>([&](auto dir) {
                        sum += (ludi::geom::step<dir()>(pawns) & empty).size();
                });
                return sum;
        }

        static constexpr auto generate(set_type const& pawns, set_type const& empty, auto& actions) noexcept // NOLINT(bugprone-exception-escape): a move list holds the most moves a position has
        {
                ludi::geom::for_each<pawn_move_directions>([&](auto dir) {
                        for (index_t<mask_type> const dest_sq : (ludi::geom::step<dir()>(pawns) & empty)) {
                                actions.emplace_back(ludi::geom::step<dir(), -1>(dest_sq), dest_sq, mask_type::promotion(Side).contains(dest_sq));
                        }
                });
        }
};

} // namespace ludi::dctl::detail

#endif // LUDI_DCTL_DETAIL_TRANSITION_PAWN_MOVES_HPP
