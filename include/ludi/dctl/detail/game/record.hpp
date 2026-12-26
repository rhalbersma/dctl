//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_GAME_RECORD_HPP
#define LUDI_DCTL_DETAIL_GAME_RECORD_HPP

#include <ludi/dctl/detail/game/draw.hpp>  // is_endgame, is_lone_kings_draw, is_reversible, is_same_balance, max_balance_moves, max_reversible_moves, min_repetition_moves, repetition_moves_step
#include <ludi/dctl/detail/game/draws.hpp> // draws, max_endgames
#include <array>                           // array
#include <algorithm>                       // max
#include <cassert>                         // assert
#include <cstddef>                         // size_t
#include <cstdint>                         // uint8_t
#include <optional>                        // nullopt, optional
#include <ranges>                          // iota
#include <vector>                          // vector

namespace ludi::dctl {

// Why a game ended undecided.
enum class draw_type : std::uint8_t
{
        repetition,
        no_progress,
        lone_kings,
        endgame_limit,
        balance_limit,
};

// The states of a game so far, which tell of the draws that its present state alone does not. Who wins is up to the
// objective, which comes first where a state ends the game both ways.
template<class State>
class record
{
        struct entry
        {
                State state;
                int reversible_moves = 0; // up to this state, since the last capture or move by a pawn
                int balance_moves    = 0; // up to this state, since the last capture or promotion

                std::array<int, max_endgames> endgame_moves = {}; // up to this state, in each kind of endgame // NOLINT(readability-redundant-member-init)
        };

        dctl::draws m_draws;
        std::vector<entry> m_entries;

public:
        [[nodiscard]] record(State const& s, dctl::draws const& d)
                : m_draws(d)
                , m_entries(1, {.state = s})
        {}

        [[nodiscard]] auto draws() const noexcept
                -> dctl::draws const&
        {
                return m_draws;
        }

        [[nodiscard]] auto state() const noexcept
                -> State const&
        {
                return m_entries.back().state;
        }

        [[nodiscard]] auto reversible_moves() const noexcept
                -> int
        {
                return m_entries.back().reversible_moves;
        }

        // By the index of the kind of endgame in the draws.
        [[nodiscard]] auto endgame_moves(std::size_t kind) const
                -> int
        {
                return m_entries.back().endgame_moves.at(kind);
        }

        [[nodiscard]] auto balance_moves() const noexcept
                -> int
        {
                return m_entries.back().balance_moves;
        }

        // How often the present state has occurred.
        [[nodiscard]] auto count() const
                -> int
        {
                return 1 + count_before(state(), 0);
        }

        // How often a state occurred in the game so far, that comes so many reversible moves after the present one.
        [[nodiscard]] auto count_before(State const& s, int num_moves) const
                -> int
        {
                auto result = 0;
                auto i      = std::max(detail::min_repetition_moves - num_moves, num_moves % detail::repetition_moves_step);
                while (i <= reversible_moves()) {
                        if (m_entries[m_entries.size() - 1 - static_cast<std::size_t>(i)].state == s) {
                                ++result;
                                i += detail::min_repetition_moves; // from one occurrence to the one before it
                        } else {
                                i += detail::repetition_moves_step;
                        }
                }
                return result;
        }

        void make(auto const& transition, auto const& action)
        {
                auto const next = transition.result(state(), action);
                auto moves      = std::array<int, max_endgames>();
                for (auto const kind : std::views::iota(0UZ, max_endgames)) {
                        auto const& e = m_draws.endgames.at(kind);
                        if (detail::is_endgame(e, next) and detail::is_endgame(e, state())) {
                                moves.at(kind) = endgame_moves(kind) + 1;
                        }
                }
                m_entries.push_back(
                        {.state            = next,
                         .reversible_moves = detail::is_reversible(action) ? reversible_moves() + 1 : 0,
                         .balance_moves    = detail::is_same_balance(state(), next) ? balance_moves() + 1 : 0,
                         .endgame_moves    = moves}
                );
        }

        void undo()
        {
                assert(m_entries.size() > 1);
                m_entries.pop_back();
        }

        // Why the game is drawn, or nullopt where it is not.
        [[nodiscard]] auto draw(auto const& transition) const
                -> std::optional<draw_type>
        {
                if (m_draws.max_repetitions != 0 and count() >= m_draws.max_repetitions) {
                        return draw_type::repetition;
                }
                if (auto const limit = detail::max_reversible_moves(m_draws, state()); limit != 0 and reversible_moves() >= limit) {
                        return draw_type::no_progress;
                }
                if (detail::is_lone_kings_draw(m_draws, transition, state())) {
                        return draw_type::lone_kings;
                }
                for (auto const kind : std::views::iota(0UZ, max_endgames)) {
                        auto const& e = m_draws.endgames.at(kind);
                        if (detail::is_endgame(e, state()) and endgame_moves(kind) >= e.max_moves) {
                                return draw_type::endgame_limit;
                        }
                }
                if (auto const limit = detail::max_balance_moves(m_draws, state()); limit != 0 and balance_moves() >= limit) {
                        return draw_type::balance_limit;
                }
                return std::nullopt;
        }
};

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_GAME_RECORD_HPP
