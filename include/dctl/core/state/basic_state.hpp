//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_STATE_BASIC_STATE_HPP
#define DCTL_CORE_STATE_BASIC_STATE_HPP

#include <dctl/core/board/mask.hpp>
#include <dctl/core/rules/type_traits.hpp>      // is_orthogonal_jumps_v, is_restricted_king_move_v
#include <dctl/core/state/color.hpp>
#include <dctl/core/state/piece.hpp>
#include <dctl/core/state/position.hpp>
#include <dctl/util/type_traits.hpp>            // set_t
#include <xstd/misc/type_traits/conditional_data_member.hpp> // conditional_data_member_t
#include <xstd/misc/type_traits/no_unique_address.hpp>       // XSTD_NO_UNIQUE_ADDRESS
#include <cassert>                              // assert
#include <utility>                              // forward

namespace dctl::core {

struct nullmove_t {};
inline constexpr auto nullmove = nullmove_t{};

template<class Board>
struct most_recently_pushed_king
{
        auto operator==(most_recently_pushed_king const&) const -> bool = default;
};

template<class Rules, class Board>
class basic_state
{
        // An orthogonal jump from the edge wraps onto the next row of a board padded by one column, such as the international one.
        static_assert(not is_orthogonal_jumps_v<Rules> or Board::padded_width - Board::embedding::grid.width >= 2);

public:
        using    rules_type = Rules;
        using    board_type = Board;
        using position_type = bwk::position<Board>;
        using     mask_type = mask_t<position_type>;
        using      set_type =  set_t<mask_type>;

private:
        position_type m_position;
        struct most_recently_pushed_king_tag {};
        [[XSTD_NO_UNIQUE_ADDRESS]] xstd::conditional_data_member_t<is_restricted_king_move_v<Rules>, most_recently_pushed_king<Board>, most_recently_pushed_king_tag> m_mrpk;
        color m_color;

        [[nodiscard]] constexpr auto assert_invariants() const noexcept
        {
                static_assert(true);
        }

        constexpr auto pass_turn() noexcept
        {
                m_color = not m_color;
        }

public:
        [[nodiscard]] constexpr basic_state(position_type const& p, color c) noexcept
        :
                m_position(p),
                m_mrpk(),
                m_color(c)
        {
                assert_invariants();
        }

        auto operator==(basic_state const&) const -> bool = default;

        [[nodiscard]] static constexpr auto initial(int separation = initial_position_gap_v<Rules> + (Board::height % 2)) noexcept
                -> basic_state
        {
                return
                {
                        {
                                mask_type::initial(black_c, separation),
                                mask_type::initial(white_c, separation)
                        },
                        color::white
                };
        }

        [[nodiscard]] constexpr auto make(auto const& a) noexcept
        {
                m_position.make(m_color, a);
                pass_turn();
                assert_invariants();
        }

        [[nodiscard]] constexpr auto make(nullmove_t) noexcept
        {
                pass_turn();
                assert_invariants();
        }

        [[nodiscard]] constexpr auto pieces(auto&&... args) const noexcept
                requires (sizeof...(args) <= 2)
        {
                return m_position.pieces(std::forward<decltype(args)>(args)...);
        }

        [[nodiscard]] constexpr auto num_pieces(auto&&... args) const noexcept
                requires (sizeof...(args) <= 2)
        {
                return m_position.num_pieces(std::forward<decltype(args)>(args)...);
        }

        [[nodiscard]] constexpr auto targets(auto c, auto p) const noexcept
                requires is_integral_constant_v<decltype(c), color> and is_integral_constant_v<decltype(p), piece>
        {
                if constexpr (p == pawn_c and is_superior_rank_jump_v<Rules>) {
                        return pieces(not c, pawn_c);
                } else {
                        return pieces(not c);
                }
        }

        [[nodiscard]] constexpr auto to_move() const noexcept
        {
                return m_color;
        }
};

}       // namespace dctl::core

#endif // DCTL_CORE_STATE_BASIC_STATE_HPP
