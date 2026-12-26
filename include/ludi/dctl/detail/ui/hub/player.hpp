//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_UI_HUB_PLAYER_HPP
#define LUDI_DCTL_DETAIL_UI_HUB_PLAYER_HPP

#include <ludi/dctl/detail/eval/weight.hpp>                // Weight
#include <ludi/dctl/detail/game/draws.hpp>                 // draws
#include <ludi/dctl/detail/game/objective.hpp>             // objective, objectives
#include <ludi/dctl/detail/game/record.hpp>                // record
#include <ludi/dctl/detail/search/iteration.hpp>           // iteration
#include <ludi/dctl/detail/search/search.hpp>              // search
#include <ludi/dctl/detail/state/basic_state.hpp>          // basic_state
#include <ludi/dctl/detail/transition/basic_successor.hpp> // basic_successor
#include <ludi/dctl/detail/ui/basic_token_set.hpp>         // basic_token_set
#include <ludi/dctl/detail/ui/hub/action.hpp>              // read_action, write_action
#include <ludi/dctl/detail/ui/hub/limits.hpp>              // limits
#include <ludi/dctl/detail/ui/squares.hpp>                 // read_squares
#include <ludi/dctl/detail/util/type_traits.hpp>           // board_t, rules_t
#include <ludi/dctl/detail/variant.hpp>                    // variant
#include <ludi/tree/search/score.hpp>                      // is_loss, is_win, loss_ply, win_ply
#include <chrono>                                          // duration
#include <cstddef>                                         // size_t
#include <format>                                          // format
#include <optional>                                        // optional
#include <ranges>                                          // split
#include <string>                                          // string
#include <string_view>                                     // string_view
#include <utility>                                         // move

namespace ludi::dctl::hub {

using token_set = basic_token_set<'B', 'W', 'e'>;

// The state of a game of one variant, and the search that chooses an action in it.
template<variant const& V, objective O = objectives::standard>
class player
{
        using state_type  = basic_state<V>;     // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
        using transition  = basic_successor<V>; // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
        using action_type = transition::action_type;

        search<state_type, O> m_search;
        record<state_type> m_game;

        // A score in men. A win counts for more than any material, and the sooner it comes, the more.
        [[nodiscard]] static auto in_men(int value)
                -> double
        {
                constexpr auto win = 1000.0;
                if (ludi::tree::is_win(value)) {
                        return win - ludi::tree::win_ply(value);
                }
                if (ludi::tree::is_loss(value)) {
                        return ludi::tree::loss_ply(value) - win;
                }
                return static_cast<double>(value) / eval::Weight<rules_t<state_type>, board_t<state_type>>::material[0];
        }

        [[nodiscard]] static auto info(iteration<action_type> const& i)
                -> std::string
        {
                constexpr auto mega = 1e6;
                auto const seconds  = std::chrono::duration<double>(i.total_time).count();
                auto const nodes    = static_cast<double>(i.total_nodes);

                auto line = std::string();
                for (auto const& a : i.actions) {
                        line += (line.empty() ? "" : " ") + write_action(a);
                }
                return std::format(
                        R"(info depth={} mean-depth={:.1f} score={:.2f} nodes={} time={:.3f} nps={:.1f} pv="{}")",
                        i.depth, i.mean_depth, in_men(i.value), i.total_nodes, seconds, seconds > 0 ? nodes / seconds / mega : 0.0, line
                );
        }

public:
        [[nodiscard]] player(std::size_t hash_size, draws const& d)
                : m_game(state_type::initial(), d)
        {
                m_search.resize_hash(hash_size);
        }

        void new_game()
        {
                m_search.clear_hash();
        }

        // Takes over the game that a list of actions, with spaces between them, makes from a position. Where either of
        // the two is not right, the game stays as it was, and the return value says what is wrong.
        [[nodiscard]] auto set_state(std::string_view position, std::string_view actions)
                -> std::optional<std::string>
        {
                auto const s = detail::read_squares<V, token_set>(position); // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
                if (not s) {
                        return std::format("illegal position {}", position);
                }
                auto game = record<state_type>(*s, m_game.draws());
                for (auto const part : std::views::split(actions, ' ')) {
                        auto const text = std::string_view(part);
                        if (text.empty()) {
                                continue;
                        }
                        auto const a = read_action(transition::actions(game.state()), text);
                        if (not a) {
                                return std::format("illegal move {}", text);
                        }
                        game.make(transition(), *a);
                }
                m_game = std::move(game);
                return std::nullopt;
        }

        // Searches for an action, and returns the answer to a go command. It sends what it finds at each depth on the way.
        [[nodiscard]] auto go(limits const& l, bool is_playing, auto stop, auto send)
                -> std::string
        {
                auto const actions = transition::actions(m_game.state());
                if (actions.empty()) {
                        return R"(error message="the side to move has no moves")";
                }
                // A game does not wait for the score of the only action there is.
                auto const depth = is_playing and actions.size() == 1 ? 1 : l.depth;
                auto const found = m_search.deepen(transition(), m_game, {.first = 1, .last = depth}, stop, [&](auto const& i) -> bool {
                        send(info(i));
                        return not ludi::tree::is_mate(i.value);
                });
                // Where the objective has ended the game, there is no line, and any action will do.
                auto const best = found.actions.empty() ? actions[0] : found.actions[0];
                auto answer     = std::format("done move={}", write_action(best));
                if (found.actions.size() > 1) {
                        answer += std::format(" ponder={}", write_action(found.actions[1]));
                }
                return answer;
        }
};

} // namespace ludi::dctl::hub

#endif // LUDI_DCTL_DETAIL_UI_HUB_PLAYER_HPP
