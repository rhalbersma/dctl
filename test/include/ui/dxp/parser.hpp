//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef CORE_UI_DXP_PARSER_HPP
#define CORE_UI_DXP_PARSER_HPP

#include <dctl/ui/dxp/message.hpp> // factory

struct Fixture
{
        dctl::dxp::factory parse;
        /*
                struct
                {
                        auto operator()(dctl::dxp::gamereq const& gr) const
                        {
                                auto const state_str = std::string(1, gr.color_to_move_first()) + gr.position();
                                return dctl::dxp::read<dctl::variants::international>{}(state_str);
                        }

                        template<class T>
                        [[noreturn]] auto operator()(T const&) const
                                -> dctl::basic_state<dctl::variants::international>
                        {
                                throw std::invalid_argument("Did not match a DXP gamereq type.");
                        }
                } to_state;
        */
};

#endif // CORE_UI_DXP_PARSER_HPP
