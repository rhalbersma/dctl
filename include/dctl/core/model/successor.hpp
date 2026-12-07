//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_MODEL_SUCCESSOR_HPP
#define DCTL_CORE_MODEL_SUCCESSOR_HPP

namespace dctl::core {

template<class State>
[[nodiscard]] constexpr auto successor(State const& state, auto const& action) noexcept
        -> State
{
        auto nrv(state);
        nrv.make(action);
        return nrv;
}

template<class State>
[[nodiscard]] constexpr auto predecessor(State const& state, auto const& action) noexcept
        -> State
{
        auto nrv(state);
        nrv.retract(action);
        return nrv;
}

} // namespace dctl::core

#endif // DCTL_CORE_MODEL_SUCCESSOR_HPP
