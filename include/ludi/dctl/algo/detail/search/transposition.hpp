//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_ALGO_DETAIL_SEARCH_TRANSPOSITION_HPP
#define LUDI_DCTL_ALGO_DETAIL_SEARCH_TRANSPOSITION_HPP

#include <ludi/dctl/algo/detail/search/bound.hpp>
#include <sstream> // stringstream

namespace ludi::dctl::algo::search {

class Transposition
{
        short int value_ : 16;     // [-32K, +32K]
        short unsigned type_ : 2;  // 4 types
        short unsigned depth_ : 7; // 128 ply
        short unsigned move_ : 7;  // 128 moves

public:
        Transposition()
                : value_{0}
                , type_{0}
                , depth_{0}
                , move_{0}
        {}

        static constexpr auto field_bits = 7U;

        Transposition(int const v, unsigned const t, int const d, int const m)
                : value_{static_cast<short>(v)}
                , type_{static_cast<unsigned short>(t & ((1U << 2) - 1))}
                , depth_{static_cast<unsigned short>(static_cast<unsigned>(d) & ((1U << field_bits) - 1))}
                , move_{static_cast<unsigned short>(static_cast<unsigned>(m) & ((1U << field_bits) - 1))}
        {}

        // value
        [[nodiscard]] auto value() const
        {
                return static_cast<int>(value_);
        }

        // upper or lower bound, or exact
        [[nodiscard]] auto type() const
        {
                return static_cast<unsigned>(type_);
        }

private:
        // implementation
        [[nodiscard]] auto has_lower_bound() const
        {
                return (type() & Bound::lower) != 0;
        }

        [[nodiscard]] auto has_upper_bound() const
        {
                return (type() & Bound::upper) != 0;
        }

        [[nodiscard]] auto is_lower_bound() const
        {
                return type() == Bound::lower;
        }

        [[nodiscard]] auto is_upper_bound() const
        {
                return type() == Bound::upper;
        }

        [[nodiscard]] auto is_exact_value() const
        {
                return type() == Bound::exact;
        }

public:
        // remaining depth to search
        [[nodiscard]] auto depth() const
        {
                return static_cast<int>(depth_);
        }

        // index of the best move
        [[nodiscard]] auto move() const
        {
                return static_cast<int>(move_);
        }

        // check for a fail low cutoff
        [[nodiscard]] auto is_fail_low(int alpha) const
        {
                return has_upper_bound() and value() <= alpha;
        }

        // check for a fail high cutoff
        [[nodiscard]] auto is_fail_high(int beta) const
        {
                return has_lower_bound() and beta <= value();
        }

        // check for a cutoff against a non-null window
        [[nodiscard]] auto is_cutoff(int alpha, int beta) const
        {
                return is_fail_low(alpha) or is_fail_high(beta);
        }

        // check for a cutoff against a null window
        [[nodiscard]] auto is_cutoff(int beta) const
        {
                return is_cutoff(beta - 1, beta);
        }

        // refined value
        [[nodiscard]] auto refined_value(int const score) const
        {
                return is_cutoff(score) ? value() : score;
        }

        static auto no_move()
        {
                return static_cast<int>((1U << field_bits) - 1);
        }

        // check for a best move
        [[nodiscard]] auto has_move() const
        {
                return move() != no_move();
        }

        // output
        [[nodiscard]] auto print_move() const
        {
                std::stringstream sstr;
                if (has_move()) {
                        sstr << move();
                } else {
                        sstr << "...";
                }
                return sstr.str();
        }
};

} // namespace ludi::dctl::algo::search

#endif // LUDI_DCTL_ALGO_DETAIL_SEARCH_TRANSPOSITION_HPP
