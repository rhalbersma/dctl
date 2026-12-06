//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_ALGO_SEARCH_SCORE_HPP
#define DCTL_ALGO_SEARCH_SCORE_HPP

#include <dctl/algo/search/ply.hpp>
#include <climits>                      // SHRT_MAX
#include <sstream>                      // stringstream
#include <string>                       // string


namespace dctl::algo::search {

// observers
inline
auto infinity() -> int
{
        return SHRT_MAX;
}

inline
auto loss_min() -> int
{
        return -(infinity() - 1);
}

inline
auto loss_max() -> int
{
        return loss_min() + MAX_MATE_MOVES;
}

inline
auto win_min() -> int
{
        return -loss_min();
}

inline
auto win_max() -> int
{
        return -loss_max();
}

inline
auto loss_value(int ply) -> int
{
        return loss_min() + ply;
}

inline
auto win_value(int ply) -> int
{
        return win_min() - ply;
}

inline
auto loss_ply(int value) -> int
{
        return value - loss_min();
}

inline
auto win_ply(int value) -> int
{
        return win_min() - value;
}

inline
auto draw_value() -> int
{
        return 0;
}

// predicates
inline
auto is_finite(int value) -> bool
{
        return -infinity() < value and value < infinity();
}

inline
auto is_infinite(int value) -> bool
{
        return not is_finite(value);
}

inline
auto is_loss(int value) -> bool
{
        return loss_min() <= value and value < loss_max();
}

inline
auto is_win(int value) -> bool
{
        return win_max() < value and value <= win_min();
}

inline
auto is_mate(int value) -> bool
{
        return is_loss(value) or is_win(value);
}

// modifiers

// loss and win values are "stretched" one step towards the edges of the [-INF, +INF] interval
inline
auto stretch(int value) -> int
{
        return value - static_cast<int>(is_loss(value)) + static_cast<int>(is_win(value));
}

// loss and win values are "squeezed" one step towards the center of the [-INF, +INF] interval
inline
auto squeeze(int value) -> int
{
        return value + static_cast<int>(is_loss(value)) - static_cast<int>(is_win(value));
}

inline
auto print(int value) -> std::string
{
        std::stringstream sstr;

        if (is_infinite(value)) {
                sstr << (value < 0 ? "-" : "+") << "INF";
        } else if (is_loss(value)) {
                sstr << "L" << loss_ply(value);
        } else if (is_win(value)) {
                sstr << "W" << win_ply(value);
        } else {
                sstr << value;
        }

        return sstr.str();
}

} // namespace dctl::algo::search


#endif // DCTL_ALGO_SEARCH_SCORE_HPP
