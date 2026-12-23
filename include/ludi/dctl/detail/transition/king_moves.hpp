//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_TRANSITION_KING_MOVES_HPP
#define LUDI_DCTL_DETAIL_TRANSITION_KING_MOVES_HPP

#include <ludi/dctl/detail/board/mask.hpp>         // basic_mask
#include <ludi/dctl/detail/transition/pattern.hpp> // move_dest
#include <ludi/dctl/detail/transition/tables.hpp>  // scan
#include <ludi/dctl/detail/transition/unroll.hpp>  // any_of, any_of_all
#include <ludi/dctl/detail/util/type_traits.hpp>   // set_t
#include <array>                                   // array
#include <cassert>                                 // assert
#include <cstddef>                                 // size_t

namespace ludi::dctl::detail {

template<class Rules, class Board>
class king_moves
{
        using mask_type = basic_mask<Board>;
        using set_type  = set_t<mask_type>;

        static constexpr auto king_move_directions = Rules::king_move_directions;

        static constexpr auto attacks_table = [] -> std::array<set_type, Board::bits()> {
                std::array<set_type, Board::bits()> result{};
                for (auto from_sq : set_type{mask_type::squares}) { // iterate a copy: GCC under -fsanitize=null holds a template static member's address non-constant, as a weak symbol may be null
                        result[from_sq] =
                                any_of_all<king_move_directions>([&](auto dir) {
                                        return scan<Board, Rules::is_long_ranged_king, false, true>(dir, from_sq);
                                });
                }
                return result;
        }();

        // Classical Approach In One Run
        // https://www.chessprogramming.org/Classical_Approach
        [[nodiscard]] static constexpr auto attacks(std::size_t from_sq, set_type const& empty) noexcept
        {
                assert(Board::is_onboard(from_sq));
                if constexpr (Rules::is_long_ranged_king) {
                        // Each ray cut beyond its blocker keeps the blocker, which the mask of empty squares removes.
                        return (attacks_table[from_sq] ^
                                any_of_all<king_move_directions>([&](auto dir) {
                                        auto const blockers = mask_type::ray(dir, from_sq) - empty;
                                        return blockers.empty() ? blockers : mask_type::ray(dir, mask_type::nearest(dir, blockers));
                                })) &
                               empty;
                } else {
                        return attacks_table[from_sq] & empty;
                }
        }

public:
        [[nodiscard]] static constexpr auto detect(set_type const& kings, set_type const& empty) noexcept
        {
                // A king of any range has a move exactly where a neighbouring square is empty.
                return any_of<king_move_directions>([&](auto dir) {
                        return not move_dest<Board>(dir, kings, empty).empty();
                });
        }

        [[nodiscard]] static constexpr auto count(set_type const& kings, set_type const& empty) noexcept
        {
                auto sum = 0UZ;
                for (auto const from_sq : kings) {
                        sum += attacks(from_sq, empty).size();
                }
                return sum;
        }

        static constexpr auto generate(set_type const& kings, set_type const& empty, auto& actions) noexcept // NOLINT(bugprone-exception-escape): a move list holds the most moves a position has
        {
                for (auto const from_sq : kings) {
                        for (auto const dest_sq : attacks(from_sq, empty)) {
                                actions.emplace_back(from_sq, dest_sq);
                        }
                }
        }
};

} // namespace ludi::dctl::detail

#endif // LUDI_DCTL_DETAIL_TRANSITION_KING_MOVES_HPP
