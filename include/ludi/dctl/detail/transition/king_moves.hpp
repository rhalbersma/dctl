//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_TRANSITION_KING_MOVES_HPP
#define LUDI_DCTL_DETAIL_TRANSITION_KING_MOVES_HPP

#include <ludi/dctl/detail/board/mask.hpp>       // basic_mask
#include <ludi/dctl/detail/util/type_traits.hpp> // set_t
#include <ludi/geom/bit_board.hpp>               // ray, step
#include <ludi/geom/fold.hpp>                    // any_of, fold_or
#include <array>                                 // array
#include <cassert>                               // assert
#include <cstddef>                               // size_t

namespace ludi::dctl::detail {

template<class Rules, class Board>
class king_moves
{
        using mask_type = basic_mask<Board>;
        using set_type  = set_t<mask_type>;

        static constexpr auto king_move_directions = Rules::king_move_directions;

        // The squares a short-ranged king steps to on an empty board.
        static constexpr auto neighbour_table = []->std::array<set_type, Board::embedding.size()>
        {
                std::array<set_type, Board::embedding.size()> result{};
                for (square_t<mask_type> const from_sq : set_type{mask_type::squares}) { // iterate a copy: GCC under -fsanitize=null holds a template static member's address non-constant, as a weak symbol may be null
                        result[static_cast<std::size_t>(from_sq)] = ludi::geom::fold_or<king_move_directions>([&](auto dir) {
                                return ludi::geom::step<dir()>(set_type{from_sq});
                        });
                }
                return result;
        }
        ();

        // The empty squares a king reaches: a long-ranged king's rays are cut at their first blocker.
        [[nodiscard]] static constexpr auto attacks(square_t<mask_type> from_sq, set_type const& empty) noexcept
        {
                assert(mask_type::squares.contains(from_sq));
                if constexpr (Rules::is_long_ranged_king) {
                        return ludi::geom::ray<king_move_directions>(from_sq, empty) & empty;
                } else {
                        return neighbour_table[static_cast<std::size_t>(from_sq)] & empty;
                }
        }

public:
        [[nodiscard]] static constexpr auto detect(set_type const& kings, set_type const& empty) noexcept
        {
                // A king of any range has a move exactly where a neighbouring square is empty.
                return ludi::geom::any_of<king_move_directions>([&](auto dir) {
                        return not(ludi::geom::step<dir()>(kings) & empty).empty();
                });
        }

        [[nodiscard]] static constexpr auto count(set_type const& kings, set_type const& empty) noexcept
        {
                auto sum = 0UZ;
                for (square_t<mask_type> const from_sq : kings) {
                        sum += attacks(from_sq, empty).size();
                }
                return sum;
        }

        // Whether a predicate holds for what makes up every move, one move at a time, up to the first one it fails for.
        [[nodiscard]] static constexpr auto all_of(set_type const& kings, set_type const& empty, auto& pred)
                -> bool
        {
                for (square_t<mask_type> const from_sq : kings) {
                        for (square_t<mask_type> const dest_sq : attacks(from_sq, empty)) {
                                if (not pred(from_sq, dest_sq)) {
                                        return false;
                                }
                        }
                }
                return true;
        }
};

} // namespace ludi::dctl::detail

#endif // LUDI_DCTL_DETAIL_TRANSITION_KING_MOVES_HPP
