//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_ALGO_SEARCH_OBJECTIVE_HPP
#define DCTL_ALGO_SEARCH_OBJECTIVE_HPP

#include <dctl/algo/search/score.hpp>
#include <dctl/core/model.hpp>
#include <iterator>                     // ssize
#include <type_traits>                  // false_type, true_type


namespace dctl::algo::search {

/* first side to run out of moves, loses */
struct NoActionsLeft;

/* first side to get a king, wins */
struct kingscourt;

struct Regular;
struct Misere;

struct FirstPlayerWin;
struct SecondPlayerWin;
struct HeuristicDraw;

template<class>
struct is_terminal;

template<>
struct is_terminal<NoActionsLeft>
{
        template<class State, class Actions>
        auto operator()(State const& s, Actions successor) const -> bool
        {
                return not successor.detect(s);
        }
};

template<>
struct is_terminal<kingscourt>
{
        template<class State>
        auto operator()(State const& s) const -> bool
        {
                return
                        (std::ssize(active_kings(s)) - std::ssize(passive_kings(s)) < 0) or
                        is_terminal<NoActionsLeft>{}(s)
                ;
        }
};

template<class>
struct terminal;

template<>
struct terminal<Regular>
{
        static auto value() -> int
        {
                return loss_min();
        }
};

template<>
struct terminal<Misere>
{
        static auto value() -> int
        {
                return -terminal<Regular>::value();
        }
};

template<class State>
auto is_cycle(State const& /*p*/) -> bool
{/*

        // a cycle needs at least 4 reversible moves
        if (p.reversible_actions() < 4) return false;

        // find the parent position at 4 ply above the current position
        auto q = grand_parent(*grand_parent(p));

        // compare the ancestor hash indices with the current hash index
        for (auto i = 4; i <= p.reversible_actions(); i += 2) {
                if (q->hash() == p.hash())
                        return true;
                q = grand_parent(*q);
        }*/
        return false;
}

template<class>
struct cycle;

template<>
struct cycle<HeuristicDraw>
{
        template<class State>
        static auto value(State const& /* p */) -> int
        {
                return draw_value();
        }
};

template<>
struct cycle<FirstPlayerWin>
{
        template<class State>
        static auto value(State const& /*p*/) -> int
        {
                return win_min();//(p.distance_to_root() % 2) ? loss_min() : win_min();
        }
};

template<>
struct cycle<SecondPlayerWin>
{
        template<class State>
        static auto value(State const& s) -> int
        {
                return -cycle<FirstPlayerWin>::value(s);
        }
};

template<class State>
auto is_no_progress(State const& s [[maybe_unused]]) -> bool
{
        using rules_type = core::rules_t<State>;

        if constexpr (core::is_restricted_reversible_moves_v<rules_type>) {
                return false;
        } else {
                return false;//s.reversible_actions() >= core::max_reversible_moves_v<core::rules_t<State>>;
        }
}

template<class State>
auto is_draw(State const& s) -> bool
{
        return is_cycle(s) or is_no_progress(s);
}

template
<
        class TerminalDetection = NoActionsLeft,
        class TerminalScoring = Regular,
        class CycleScoring = HeuristicDraw
>
struct GameObjective
{
        template<class State, class Actions>
        static auto value(State const& s, Actions successor) -> int
        {
                if (is_cycle(s)) {
                        return cycle<CycleScoring>::value(s);
                }

                if (is_terminal<TerminalDetection>{}(s, successor)) {
                        return terminal<TerminalScoring>::value();
                }

                return -infinity();
        }
};

} // namespace dctl::algo::search


#endif // DCTL_ALGO_SEARCH_OBJECTIVE_HPP
