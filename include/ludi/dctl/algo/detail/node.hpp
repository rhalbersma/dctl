//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_ALGO_DETAIL_NODE_HPP
#define LUDI_DCTL_ALGO_DETAIL_NODE_HPP

#include <ludi/dctl/detail/transition/basic_successor.hpp> // basic_successor
#include <cassert>                                         // assert
#include <cstdint>                                         // uint64_t
#include <tuple>                                           // tie

namespace ludi::dctl::algo {

template<class State, class Action>
class node
{
        constexpr auto is_root() const noexcept
        {
                return m_parent == nullptr and
                       m_action == nullptr;
        }

        constexpr auto is_child() const noexcept
        {
                return m_parent and
                       m_action and
                       m_state == basic_successor<State::spec>::result(m_parent->m_state, *m_action);
        }

        State m_state;
        node const* m_parent   = nullptr;
        Action const* m_action = nullptr;
        int m_cost{};
        uint64_t m_hash{};

public:
        using state_type  = State;
        using action_type = Action;

        explicit constexpr node(State const& s) noexcept
                : m_state{s}

        {
                assert(is_root());
        }

        constexpr node(node const& n, Action const& a) noexcept
                : m_state{basic_successor<State::spec>::result(n.m_state, a)}
                , m_parent{&n}
                , m_action{&a}
                , m_cost{n.m_cost + 1}

        {
                assert(is_child());
        }

        constexpr auto operator==(node const& other) const noexcept
        {
                return this->tied() == other.tied();
        }

        constexpr auto operator<=>(node const& other) const noexcept
        {
                return this->tied() <=> other.tied();
        }

        constexpr auto state() const noexcept -> auto const&
        {
                return m_state;
        }

        auto cost() const
        {
                return m_cost;
        }

        auto hash() const
        {
                return 0ULL;
        } // m_hash; }

        constexpr auto tied() const
        {
                return std::tie(m_state);
        }
};

template<class Node, class State>
constexpr auto root(State const& s) noexcept
{
        return Node{s};
}

template<class Node, class Action>
constexpr auto child(Node const& n, Action const& a) noexcept
{
        return Node{n, a};
}

/*
template<class State, class Action>
class node
{
        State state_;
        node const* parent_;
        std::optional<Action> action_;
public:
        constexpr node(State const& s, node const* n = nullptr, std::optional<Action> const& a = std::nullopt_t) noexcept
        :
                state_{s},
                parent_{n},
                action_{a}
        {}

        template<class Problem>
        auto expand(Problem const& problem)
        {
                auto const actions = problem.actions(state_);
                std::vector<node> children(actions.size());
                std::transform(actions.cbegin(), actions.cend(), children.begin(), [](auto const& action) {
                        return child_node(problem, action);
                });
                return children;
        }

        template<class Problem, class Action>
        auto child_node(Problem const& problem, Action const& action) const
        {
                return node{problem.result(state_, action), this, action};
        }

        auto solution() const
        {
                auto const p = path();
                std::vector<Action> s(p.size() - 1);
                std::transform(std::next(p.cbegin()), p.cend(), s.begin(), [](auto const& n) {
                        assert(n.action_);
                        return *n.action_;
                });
                return s;
        }

        auto path() const
        {
                std::vector<node> p;
                auto const* n = this;
                do {
                        p.push_back(*n);
                        n = n->parent_;
                } while (n != nullptr);
                std::reverse(p.begin(), p.end());
                return p;
        }
};

template<class T, class InternalHash = acme::fnv1a>
class wrap
{
        T m_value;
        typename InternalHash::result_type m_hash;
public:
        explicit wrap(T const& u) noexcept
        :       m_value{u}
        ,       m_hash{xstd::uhash<InternalHash>{}(m_value)}
        {}

};

std::unordered_set<wrap, acme::identity_hash>;
*/
} // namespace ludi::dctl::algo

#endif // LUDI_DCTL_ALGO_DETAIL_NODE_HPP
