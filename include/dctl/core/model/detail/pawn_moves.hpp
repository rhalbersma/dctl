//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_MODEL_DETAIL_PAWN_MOVES_HPP
#define DCTL_CORE_MODEL_DETAIL_PAWN_MOVES_HPP

#include <dctl/core/board/direction.hpp>          // transform
#include <dctl/core/board/mask.hpp>               // basic_mask
#include <dctl/core/model/detail/orientation.hpp> // oriented
#include <dctl/core/model/detail/pattern.hpp>     // move_dest
#include <dctl/core/model/detail/unroll.hpp>      // any_of, for_each
#include <dctl/core/state/color.hpp>              // color, color_
#include <dctl/util/type_traits.hpp>              // set_t

namespace dctl::core::detail {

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

} // namespace dctl::core::detail

#endif // DCTL_CORE_MODEL_DETAIL_PAWN_MOVES_HPP
