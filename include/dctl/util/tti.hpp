//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_UTIL_TTI_HPP
#define DCTL_UTIL_TTI_HPP

#define PP_TTI_STATIC_MEMBER(NAME, DEFAULT)     \
                                                \
template<class T>                               \
inline constexpr auto NAME ## _v = []() -> auto {  \
        if constexpr (requires { T::NAME; }) {  \
            return T::NAME;                     \
        } else {                                \
            return DEFAULT;                     \
        }                                       \
}();                                            \

#endif // DCTL_UTIL_TTI_HPP
