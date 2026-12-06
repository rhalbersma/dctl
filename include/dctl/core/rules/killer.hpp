//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_RULES_KILLER_HPP
#define DCTL_CORE_RULES_KILLER_HPP

namespace dctl::core {
namespace block_adl {

// http://www.mindsports.nl/index.php/arena/draughts/382-killer-draughts-rules
template<class Parent>
struct killer
:
        Parent
{
        static constexpr auto is_halt_behind_king = true;
};

}       // namespace block_adl

using block_adl::killer;

}       // dctl::core

#endif // DCTL_CORE_RULES_KILLER_HPP
