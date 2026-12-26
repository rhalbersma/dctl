//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_EVAL_DELTA_HPP
#define LUDI_DCTL_DETAIL_EVAL_DELTA_HPP

#include <ludi/dctl/detail/eval/feature.hpp>   // Feature
#include <ludi/dctl/detail/game/objective.hpp> // objective, objectives
#include <ludi/dctl/detail/state/color.hpp>    // not_

namespace ludi::dctl::eval {

template<class Color>
class Delta
{
private:
        using Active  = Feature<Color>;
        using Passive = Feature<not_<Color>>;

public:
        template<objective O = objectives::standard, class State>
        static auto value(State const& s)
        {
                return Active::template value<O>(s) - Passive::template value<O>(s);
        }

        template<class State>
        static auto material(State const& s)
        {
                return Active::material(s) - Passive::material(s);
        }

        template<class State>
        static auto tempo(State const& s)
        {
                return Active::tempo(s) - Passive::tempo(s);
        }

        template<class State>
        static auto center(State const& s)
        {
                return Active::center(s) - Passive::center(s);
        }

        template<class State>
        static auto balance(State const& s)
        {
                return Active::balance(s) - Passive::balance(s);
        }

        template<class State>
        static auto mobility(State const& s)
        {
                return Active::mobility(s) - Passive::mobility(s);
        }
};

} // namespace ludi::dctl::eval

#endif // LUDI_DCTL_DETAIL_EVAL_DELTA_HPP
