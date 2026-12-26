//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_EVAL_FEATURE_HPP
#define LUDI_DCTL_DETAIL_EVAL_FEATURE_HPP

#include <ludi/dctl/detail/eval/weight.hpp>                    // Weight
#include <ludi/dctl/detail/game/objective.hpp>                 // objective, objectives
#include <ludi/dctl/detail/rules/type_traits.hpp>              // drop_duplicates_tag
#include <ludi/dctl/detail/state/piece.hpp>                    // king_c, pawn_c
#include <ludi/dctl/detail/transition/successor_generator.hpp> // successor_generator
#include <ludi/dctl/detail/util/type_traits.hpp>               // board_t, mask_t, rules_t
#include <cstdlib>                                             // abs
#include <type_traits>                                         // remove_cvref_t

namespace ludi::dctl::eval {

template<class Color>
class Feature
{
public:
        // In a misère game it is the pieces that one wants to be rid of. The rest is as good there as elsewhere: a side that
        // gets ahead, and has more actions to choose from, can force the other to capture.
        template<objective O = objectives::standard>
        static auto value(auto const& state)
        {
                auto score = 0;
                score += O.is_misere ? -material(state) : material(state);
                score += tempo(state);
                score += center(state);
                score += balance(state);
                score += mobility(state);
                return score;
        }

        static auto material(auto const& state)
        {
                using state_type = std::remove_cvref_t<decltype(state)>;
                using rules_type = rules_t<state_type>;
                using board_type = board_t<state_type>;
                return (Weight<rules_type, board_type>::material[0] * static_cast<int>(state.num_pieces(Color{}, pawn_c))) +
                       (Weight<rules_type, board_type>::material[1] * static_cast<int>(state.num_pieces(Color{}, king_c)));
        }

        static auto tempo(auto const& state)
        {
                using state_type = std::remove_cvref_t<decltype(state)>;
                using rules_type = rules_t<state_type>;
                using board_type = board_t<state_type>;
                using mask_type  = mask_t<state_type>;
                auto score       = 0;
                for (auto i = 1; i < board_type::height; ++i) {
                        score += Weight<rules_type, board_type>::tempo(i) *
                                 static_cast<int>((state.pieces(Color{}) & mask_type::rank(Color{}, i)).size());
                }
                return score;
        }

        static auto center(auto const& state)
        {
                using state_type = std::remove_cvref_t<decltype(state)>;
                using rules_type = rules_t<state_type>;
                using board_type = board_t<state_type>;
                using mask_type  = mask_t<state_type>;
                auto score       = 0;
                for (auto i = 1; i < board_type::width / 2; ++i) {
                        score += Weight<rules_type, board_type>::center(i) *
                                 (static_cast<int>((state.pieces(Color{}) & mask_type::file(Color{}, i)).size()) +
                                  static_cast<int>((state.pieces(Color{}) & mask_type::file(not Color{}, i)).size()));
                }
                return score;
        }

        static auto balance(auto const& state)
        {
                using state_type = std::remove_cvref_t<decltype(state)>;
                using rules_type = rules_t<state_type>;
                using board_type = board_t<state_type>;
                using mask_type  = mask_t<state_type>;
                auto score       = 0;
                for (auto i = 0; i < board_type::width / 2; ++i) {
                        score += Weight<rules_type, board_type>::balance(i) *
                                 (static_cast<int>((state.pieces(Color{}) & mask_type::file(Color{}, i)).size()) -
                                  static_cast<int>((state.pieces(Color{}) & mask_type::file(not Color{}, i)).size()));
                }
                return -abs(score);
        }

        static auto mobility(auto const& state)
        {
                using state_type = std::remove_cvref_t<decltype(state)>;
                using rules_type = rules_t<state_type>;
                using board_type = board_t<state_type>;
                return Weight<rules_type, board_type>::mobility * static_cast<int>(detail::successor_generator<drop_duplicates_tag>::template count<Color>(state));
        }
};

} // namespace ludi::dctl::eval

#endif // LUDI_DCTL_DETAIL_EVAL_FEATURE_HPP
