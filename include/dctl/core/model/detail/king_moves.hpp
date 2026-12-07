//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_MODEL_DETAIL_KING_MOVES_HPP
#define DCTL_CORE_MODEL_DETAIL_KING_MOVES_HPP

#include <dctl/core/board/mask.hpp>            // basic_mask
#include <dctl/core/model/detail/index_of.hpp> // index_of
#include <dctl/core/model/detail/pattern.hpp>  // move_dest
#include <dctl/core/model/detail/tables.hpp>   // board_scan_sq_dir, board_scan_dir_sq, scan
#include <dctl/util/type_traits.hpp>           // set_t
#include <tabula/tuple.hpp>                    // any_of, any_of_all, for_each
#include <array>                               // array
#include <cassert>                             // assert
#include <cstddef>                             // size_t
#include <type_traits>                         // decay_t

namespace dctl::core::detail {

template<class Rules, class Board>
class king_moves
{
        using mask_type = basic_mask<Board>;
        using set_type  = set_t<mask_type>;

        static constexpr auto king_move_directions = Rules::king_move_directions;

        using king_move_directions_t   = std::decay_t<decltype(king_move_directions)>;
        using basic_king_move_scan     = board_scan_sq_dir<Board, king_move_directions_t, Rules::is_long_ranged_king, false, true>;
        using basic_blocker_and_beyond = board_scan_dir_sq<Board, king_move_directions_t, true, true, true>;

        template<class Direction>
        [[nodiscard]] static constexpr auto king_move_scan(std::size_t from_sq) noexcept
        {
                assert(Board::is_onboard(from_sq));
                return basic_king_move_scan{}(from_sq, index_of<Direction>(king_move_directions));
        }

        template<class Direction>
        [[nodiscard]] static constexpr auto blocker_and_beyond(std::size_t from_sq) noexcept
                requires Rules::is_long_ranged_king
        {
                assert(Board::is_onboard(from_sq));
                return basic_blocker_and_beyond{}(from_sq, index_of<Direction>(king_move_directions));
        }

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
                        return attacks_table[from_sq] ^
                               tabula::any_of_all(king_move_directions, [&](auto dir) {
                                       using direction_t   = decltype(dir);
                                       auto const blockers = king_move_scan<direction_t>(from_sq) - empty;
                                       return blockers.empty() ? blockers : blocker_and_beyond<direction_t>(basic_mask<Board>::nearest(direction_t{}, blockers));
                               });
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
                // Kings block one another, so each square a direction reaches is reached from one king only.
                auto sum = 0UZ;
                tabula::for_each(king_move_directions, [&](auto dir) {
                        if constexpr (Rules::is_long_ranged_king) {
                                sum += (mask_type::fill(dir, kings, empty) - kings).size();
                        } else {
                                sum += move_dest<Board, decltype(dir)>{}(kings, empty).size();
                        }
                });
                return sum;
        }

        static constexpr auto generate(set_type const& kings, set_type const& empty, auto& actions) noexcept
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
