//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_RULES_RULES_HPP
#define LUDI_DCTL_DETAIL_RULES_RULES_HPP

#include <ludi/dctl/detail/state/color.hpp> // color
#include <array>                            // array
#include <cstddef>                          // ptrdiff_t, size_t
#include <cstdint>                          // uint8_t
#include <initializer_list>                 // initializer_list

namespace ludi::dctl {

// A criterion by which one capture takes precedence over another, the greater value winning.
enum class precedence_criterion : std::uint8_t
{
        quantity, // the number of pieces captured
        regality, // the number of kings captured
        modality, // capturing with a king
        priority, // the order of the captured kings, the sooner the better
        totality, // the pieces captured, a king counting as almost two: the fewer kings the better at equal count
        rapidity, // the order of the first captured king alone: a robustness check, which no variant states
};

// The precedence criteria a variant states, in the order they decide. Empty, any capture may be made.
struct precedence_criteria
{
        static constexpr auto capacity = 4UZ;

        std::array<precedence_criterion, capacity> m_criteria{};
        std::size_t m_size = 0;

        constexpr precedence_criteria() = default;

        // More criteria than the capacity throw, which a constant expression cannot.
        constexpr precedence_criteria(std::initializer_list<precedence_criterion> criteria)
        {
                for (auto const c : criteria) {
                        m_criteria.at(m_size++) = c;
                }
        }

        [[nodiscard]] constexpr auto size() const noexcept -> std::size_t
        {
                return m_size;
        }

        [[nodiscard]] constexpr auto empty() const noexcept -> bool
        {
                return m_size == 0;
        }

        [[nodiscard]] constexpr auto begin() const noexcept
        {
                return m_criteria.begin();
        }

        [[nodiscard]] constexpr auto end() const noexcept
        {
                return m_criteria.begin() + static_cast<std::ptrdiff_t>(m_size);
        }

        [[nodiscard]] constexpr auto operator[](std::size_t n) const noexcept -> precedence_criterion
        {
                return m_criteria[n];
        }

        [[nodiscard]] friend auto operator==(precedence_criteria const&, precedence_criteria const&) -> bool = default;
};

// The rules of a draughts variant as its rulebook states them, each defaulting to the most common choice.
struct rules
{
        // The start
        color first_to_move = color::white;

        // The movement
        int initial_position_gap = 2;
        bool is_long_ranged_king = false;
        bool is_orthogonal_jumps = false;
        int max_same_king_move   = 0;

        // The capture
        bool is_backward_pawn_jump = false;
        bool is_superior_rank_jump = false;
        bool is_land_behind_piece  = false;
        bool is_halt_behind_king   = false;
        bool is_occupied_origin    = false;
        bool is_passing_capture    = false;
        bool is_passing_promotion  = false;

        // The initializer lets a variant leave the member out, which both GCC and Clang warn about without one.
        precedence_criteria precedence = {}; // NOLINT(readability-redundant-member-init)

        // The notation
        bool is_algebraic_notation = false;
        char pushsep               = '-';
        char jumpsep               = 'x';

        [[nodiscard]] friend auto operator==(rules const&, rules const&) -> bool = default;
};

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_RULES_RULES_HPP
