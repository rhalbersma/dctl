//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_MODEL_DETAIL_PAWN_MOVES_HPP
#define DCTL_CORE_MODEL_DETAIL_PAWN_MOVES_HPP

#include <dctl/core/board/direction.hpp>          // direction_c, reverse
#include <dctl/core/board/mask.hpp>               // basic_mask
#include <dctl/core/model/detail/orientation.hpp> // oriented
#include <dctl/core/model/detail/pattern.hpp>     // move_dest
#include <dctl/core/model/detail/stride.hpp>      // prev
#include <dctl/core/rules/type_traits.hpp>        // pawn_move_directions_v
#include <dctl/core/state/color.hpp>              // color, color_
#include <dctl/util/type_traits.hpp>              // set_t
#include <tabula/tuple.hpp>                       // accumulate, any_of, for_each

namespace dctl::core::detail {

template<class...>
class pawn_moves;

template<class Rules, class Board, color Side, class ReverseGenerator>
class pawn_moves<Rules, Board, color_<Side>, ReverseGenerator>
{
        using mask_type = basic_mask<Board>;
        using set_type  = set_t<mask_type>;

        static constexpr auto pawn_move_directions = tabula::transform(pawn_move_directions_v<Rules>, [](auto dir) {
                return direction_c<oriented<(Side == color::black) != ReverseGenerator::value>(dir)>{};
        });

public:
        [[nodiscard]] static constexpr auto detect(set_type const& pawns, set_type const& empty) noexcept
        {
                return tabula::any_of(pawn_move_directions, [&](auto dir) {
                        return not move_dest<Board, decltype(dir)>{}(pawns, empty).empty();
                });
        }

        [[nodiscard]] static constexpr auto count(set_type const& pawns, set_type const& empty) noexcept
        {
                return tabula::accumulate(
                        tabula::transform(pawn_move_directions, [&](auto dir) {
                                return move_dest<Board, decltype(dir)>{}(pawns, empty).size();
                        })
                );
        }

        static constexpr auto generate(set_type const& pawns, set_type const& empty, auto& actions) noexcept
        {
                tabula::for_each(pawn_move_directions, [&](auto dir) {
                        using direction_t = decltype(dir);
                        for (auto const dest_sq : move_dest<Board, direction_t>{}(pawns, empty)) {
                                actions.emplace_back(prev<Board, direction_t>{}(dest_sq), dest_sq, mask_type::promotion(Side).contains(dest_sq));
                        }
                });
        }
};

} // namespace dctl::core::detail

#endif // DCTL_CORE_MODEL_DETAIL_PAWN_MOVES_HPP
