//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_EGDB_DETAIL_INDEX_HPP
#define DCTL_EGDB_DETAIL_INDEX_HPP

#include <dctl/egdb/detail/binomial.hpp>        // choose
#include <dctl/detail/state/color.hpp>          // black_c, white_c
#include <dctl/detail/state/piece.hpp>          // king_c, pawn_c
#include <dctl/detail/state/position/legal.hpp> // is_off_board_pieces, is_overlapping_pieces, is_promoted_pawns
#include <dctl/detail/util/type_traits.hpp>     // board_t, set_t
#include <cassert>                              // assert
#include <cstddef>                              // size_t
#include <cstdint>                              // uint64_t
#include <iostream>
#include <numeric>  // accumulate
#include <optional> // nullopt, optional
#include <sstream>  // stringstream

namespace dctl::egdb {

// https://en.wikipedia.org/wiki/Combinatorial_number_system
// https://en.wikipedia.org/wiki/Lexicographical_order#Colexicographic_order
// https://en.wikipedia.org/wiki/Lexicographical_order#Finite_subsets

template<class IntSet, class UnaryFunction>
auto reverse_colex_rank_combination(IntSet const& is, UnaryFunction fun)
{
        return std::accumulate(is.rbegin(), is.rend(), std::uint64_t{0}, [&, i = 1UZ](auto const result, auto const sq) mutable {
                return result + choose(fun(sq), i++);
        });
}

template<class IntSet, class UnaryFunction>
auto colex_rank_combination(IntSet const& is, UnaryFunction fun)
{
        return std::accumulate(is.begin(), is.end(), std::uint64_t{0}, [&, i = 1UZ](auto const result, auto const sq) mutable {
                return result + choose(fun(sq), i++);
        });
}

template<class IntSet, class UnaryFunction>
auto colex_unrank_combination(std::uint64_t index, std::size_t const N, std::size_t const K, UnaryFunction fun)
        -> IntSet
{
        assert(K <= N);
        assert(index < choose(N, K));
        IntSet is;
        for (auto sq = N - 1, i = K; i > 0; index -= choose(sq--, i--)) {
                while (choose(sq, i) > index) {
                        --sq;
                }
                is.insert(fun(sq));
        }
        assert(is.size() == K);
        return is;
}

// https://en.wikipedia.org/wiki/Mixed_radix

// TODO: leading rank, leading rank configuration, subleading rank
template<class Position>
class subdivision
{
public:
        using board_type = board_t<Position>;
        using mask_type  = mask_t<Position>;
        using set_type   = set_t<Position>;

        static constexpr auto bp_squares = (mask_type::squares - mask_type::promotion(black_c)).size();
        static constexpr auto wp_squares = (mask_type::squares - mask_type::promotion(white_c)).size();
        static constexpr auto bk_squares = mask_type::squares.size();
        static constexpr auto wk_squares = mask_type::squares.size();

        std::size_t n_count, b_count, w_count;
        std::size_t bp_count, wp_count, bk_count, wk_count;
        std::uint64_t wk_radix, bk_radix, wp_radix, bp_radix;
        std::uint64_t wk_value{1}, bk_value, wp_value, bp_value;
        std::uint64_t m_size, m_legal;

        using position_type = Position;
        using index_type    = std::uint64_t;

        subdivision(std::size_t const b, std::size_t const w, std::size_t const bp, std::size_t const wp)
                : n_count{b + w}
                , b_count{b}
                , w_count{w}
                , bp_count{bp}
                , wp_count{wp}
                , bk_count{b - bp}
                , wk_count{w - wp}
                , wk_radix{choose(wk_squares, wk_count)}
                , bk_radix{choose(bk_squares, bk_count)}
                , wp_radix{choose(wp_squares, wp_count)}
                , bp_radix{choose(bp_squares, bp_count)}
                ,

                bk_value{wk_radix * wk_value}
                , wp_value{bk_radix * bk_value}
                , bp_value{wp_radix * wp_value}
                , m_size{bp_radix * bp_value}
                , m_legal{count_legal()}
        {}

        [[nodiscard]] auto size() const noexcept
        {
                return m_size;
        }

        [[nodiscard]] auto legal() const noexcept
        {
                return m_legal;
        }

        [[nodiscard]] auto to_string() const
        {
                std::stringstream s;
                s << "db" << n_count << "-" << b_count << w_count << "-" << bp_count << wp_count;
                return s.str();
        }

        [[nodiscard]] auto index(position_type const& p) const
        {
                auto const bp = p.pieces(black_c, pawn_c);
                auto const wp = p.pieces(white_c, pawn_c);
                auto const bk = p.pieces(black_c, king_c);
                auto const wk = p.pieces(white_c, king_c);

                auto const bp_digit = reverse_colex_rank_combination(bp, bp_ext);
                auto const wp_digit = colex_rank_combination(wp, wp_ext);
                auto const bk_digit = reverse_colex_rank_combination(bk, bk_ext);
                auto const wk_digit = colex_rank_combination(wk, wk_ext);

                assert(bp_digit < bp_radix);
                assert(wp_digit < wp_radix);
                assert(bk_digit < bk_radix);
                assert(wk_digit < wk_radix);

                auto const n =
                        (bp_digit * bp_value) +
                        (wp_digit * wp_value) +
                        (bk_digit * bk_value) +
                        (wk_digit * wk_value);
                assert(wk_value == 1);
                assert(n < size());
                return n;
        }

        [[nodiscard]] auto position(index_type n) const
                -> std::optional<position_type>
        {
                assert(n < size());

                auto const bp_digit = n / bp_value;
                n %= bp_value;
                auto const wp_digit = n / wp_value;
                n %= wp_value;
                auto const bk_digit = n / bk_value;
                n %= bk_value;
                auto const wk_digit = n / wk_value;
                assert(wk_value == 1);

                assert(bp_digit < bp_radix);
                assert(wp_digit < wp_radix);
                assert(bk_digit < bk_radix);
                assert(wk_digit < wk_radix);

                auto const bp = colex_unrank_combination<set_type>(bp_digit, bp_squares, bp_count, bp_dep);
                auto const wp = colex_unrank_combination<set_type>(wp_digit, wp_squares, wp_count, wp_dep);
                auto const bk = colex_unrank_combination<set_type>(bk_digit, bk_squares, bk_count, bk_dep);
                auto const wk = colex_unrank_combination<set_type>(wk_digit, wk_squares, wk_count, wk_dep);

                if (is_overlapping_pieces(bp, wp, bk, wk)) {
                        return std::nullopt;
                }

                assert(not is_off_board_pieces<board_type>(bp | wp | bk | wk));
                assert(not is_promoted_pawns<board_type>(bp, wp));
                return position_type(bp, wp, bk, wk);
        }

private:
        [[nodiscard]] auto count_legal() const
        {
                auto const b0_squares     = mask_type::promotion(white_c).size();
                auto const w0_squares     = mask_type::promotion(black_c).size();
                auto const center_squares = board_type::squares() - b0_squares - w0_squares;
                auto n                    = std::uint64_t{0};
                for (auto b0_count = 0UZ; b0_count <= std::min(b0_squares, bp_count); ++b0_count) {
                        for (auto w0_count = 0UZ; w0_count <= std::min(w0_squares, wp_count); ++w0_count) {
                                n +=
                                        choose(b0_squares, b0_count) *
                                        choose(w0_squares, w0_count) *
                                        choose(center_squares, bp_count - b0_count) *
                                        choose(center_squares - (bp_count - b0_count), wp_count - w0_count) *
                                        choose(bk_squares - bp_count - wp_count, bk_count) *
                                        choose(wk_squares - bp_count - wp_count - bk_count, wk_count);
                        }
                }
                return n;
        }

        static auto bp_ext(std::size_t n)
        {
                return bp_squares - 1 - board_type::numeric0(n);
        }

        static auto wp_ext(std::size_t n)
        {
                return board_type::numeric0(n) - (wk_squares - wp_squares);
        }

        static auto bk_ext(std::size_t n)
        {
                return bk_squares - 1 - board_type::numeric0(n);
        }

        static auto wk_ext(std::size_t n)
        {
                return board_type::numeric0(n);
        }

        static auto bp_dep(std::size_t n)
        {
                return board_type::embedding0(bp_squares - 1 - n);
        }

        static auto wp_dep(std::size_t n)
        {
                return board_type::embedding0(n + (wk_squares - wp_squares));
        }

        static auto bk_dep(std::size_t n)
        {
                return board_type::embedding0(bk_squares - 1 - n);
        }

        static auto wk_dep(std::size_t n)
        {
                return board_type::embedding0(n);
        }
};

} // namespace dctl::egdb

#endif // DCTL_EGDB_DETAIL_INDEX_HPP
