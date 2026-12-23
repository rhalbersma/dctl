//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_STATE_HASH_HPP
#define LUDI_DCTL_DETAIL_STATE_HASH_HPP

#include <ludi/dctl/detail/state/basic_state.hpp>               // basic_state
#include <ludi/dctl/detail/state/color.hpp>                     // black_c, color, white_c
#include <ludi/dctl/detail/state/most_recently_pushed_king.hpp> // most_recently_pushed_king
#include <ludi/dctl/detail/state/piece.hpp>                     // king_c
#include <ludi/dctl/detail/util/type_traits.hpp>                // rules_t
#include <ludi/dctl/detail/variant.hpp>                         // variant
#include <xstd/bits/bit_functional/bit_hash.hpp>                // bit_hash_append
#include <boost/hash2/get_integral_result.hpp>                  // get_integral_result
#include <boost/hash2/hash_append.hpp>                          // hash_append, hash_append_tag
#include <boost/hash2/xxhash.hpp>                               // xxhash_64
#include <array>                                                // array
#include <cstddef>                                              // size_t
#include <cstdint>                                              // uint16_t
#include <functional>                                           // hash

namespace ludi::dctl {

// Hash2's hooks, found by ADL, append what makes two values equal, whichever way a position lays it out.

// The squares and the counts in one block, which costs a hash algorithm a single update.
template<class Provider, class Hash, class Flavor, class Rules, class Board>
constexpr auto tag_invoke(boost::hash2::hash_append_tag const& /* tag */, Provider const& pr, Hash& h, Flavor const& f, most_recently_pushed_king<Rules, Board> const* v) noexcept
        -> void
{
        auto const narrow = [](auto n) -> std::uint16_t { return static_cast<std::uint16_t>(static_cast<std::size_t>(n)); };
        pr.hash_append(h, f, std::array{narrow(v->index(color::black)), narrow(v->index(color::white)), narrow(v->count(color::black)), narrow(v->count(color::white))});
}

// The sets of pieces are appended as their bits, where Hash2 would append a set one square at a time.
template<class Provider, class Hash, class Flavor, variant const& V>
constexpr auto tag_invoke(boost::hash2::hash_append_tag const& /* tag */, Provider const& pr, Hash& h, Flavor const& f, basic_state<V> const* v) noexcept // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
        -> void
{
        xstd::bit_hash_append(h, f, v->pieces(black_c));
        xstd::bit_hash_append(h, f, v->pieces(white_c));
        xstd::bit_hash_append(h, f, v->pieces(king_c));
        if constexpr (rules_t<basic_state<V>>::is_restricted_king_move) { // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
                pr.hash_append(h, f, v->pushed_king());
        }
        pr.hash_append(h, f, v->to_move());
}

} // namespace ludi::dctl

// [namespace.std]/2 admits specializing for a program-defined type.
template<ludi::dctl::variant const& V>
struct std::hash<ludi::dctl::basic_state<V>> // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
{
        [[nodiscard]] static constexpr auto operator()(ludi::dctl::basic_state<V> const& s) noexcept // NOLINT(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized
                -> std::size_t
        {
                auto h = boost::hash2::xxhash_64();
                boost::hash2::hash_append(h, {}, s);
                return boost::hash2::get_integral_result<std::size_t>(h);
        }
};

#endif // LUDI_DCTL_DETAIL_STATE_HASH_HPP
