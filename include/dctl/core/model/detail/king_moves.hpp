//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_MODEL_DETAIL_KING_MOVES_HPP
#define DCTL_CORE_MODEL_DETAIL_KING_MOVES_HPP

#include <dctl/core/board/mask.hpp>           // basic_mask
#include <dctl/core/model/detail/pattern.hpp> // move_dest
#include <dctl/core/model/detail/tables.hpp>  // scan
#include <dctl/util/type_traits.hpp>          // set_t
#include <tabula/tuple.hpp>                   // any_of, any_of_all
#include <array>                              // array
#include <cassert>                            // assert
#include <cstddef>                            // size_t

namespace dctl::core::detail {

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
                                tabula::any_of_all(king_move_directions, [&](auto dir) {
                                        return scan<Board, decltype(dir), Rules::is_long_ranged_king, false, true>(from_sq);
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
                                tabula::any_of_all(king_move_directions, [&](auto dir) {
                                        using direction_t   = decltype(dir);
                                        auto const blockers = mask_type::ray(direction_t::value, from_sq) - empty;
                                        return blockers.empty() ? blockers : mask_type::ray(direction_t::value, mask_type::nearest(direction_t{}, blockers));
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
                return tabula::any_of(king_move_directions, [&](auto dir) {
                        return not move_dest<Board, decltype(dir)>{}(kings, empty).empty();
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

} // namespace dctl::core::detail

#endif // DCTL_CORE_MODEL_DETAIL_KING_MOVES_HPP
