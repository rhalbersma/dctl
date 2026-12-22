//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef CORE_UI_DXP_PARSER_HPP
#define CORE_UI_DXP_PARSER_HPP

#include <ludi/dctl/ui/dxp/message.hpp> // factory

struct Fixture
{
        ludi::dctl::dxp::factory parse;
        /*
                struct
                {
                        auto operator()(ludi::dctl::dxp::gamereq const& gr) const
                        {
                                auto const state_str = std::string(1, gr.color_to_move_first()) + gr.position();
                                return ludi::dctl::dxp::read<ludi::dctl::variants::international>{}(state_str);
                        }

                        template<class T>
                        [[noreturn]] auto operator()(T const&) const
                                -> ludi::dctl::basic_state<ludi::dctl::variants::international>
                        {
                                throw std::invalid_argument("Did not match a DXP gamereq type.");
                        }
                } to_state;
        */
};

#endif // CORE_UI_DXP_PARSER_HPP
