//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_SEARCH_TABLE_HPP
#define LUDI_DCTL_DETAIL_SEARCH_TABLE_HPP

#include <ludi/dctl/detail/state/color.hpp>       // black_c, color, white_c
#include <ludi/dctl/detail/state/piece.hpp>       // king_c
#include <ludi/dctl/detail/util/hash/extract.hpp> // UpperBits
#include <ludi/dctl/detail/util/hash/map.hpp>     // set_associative_cache
#include <ludi/dctl/detail/util/hash/replace.hpp> // EmptyOldMin, Shallowest
#include <ludi/dctl/detail/util/type_traits.hpp>  // rules_t
#include <ludi/tree/search/transposition.hpp>     // transposition
#include <xstd/bits/bit_set/hash.hpp>             // IWYU pragma: keep; hash
#include <boost/container_hash/hash.hpp>          // hash_combine
#include <cstddef>                                // size_t
#include <functional>                             // hash
#include <utility>                                // to_underlying

namespace ludi::dctl::detail::search {

// The pieces of either color, the kings, the side to move and any counted king moves, which tell two states apart.
struct state_hash
{
        template<class State>
        [[nodiscard]] auto operator()(State const& s) const
                -> std::size_t
        {
                auto const hash = std::hash<typename State::set_type>();
                auto seed       = static_cast<std::size_t>(std::to_underlying(s.to_move()));
                boost::hash_combine(seed, hash(s.pieces(black_c)));
                boost::hash_combine(seed, hash(s.pieces(white_c)));
                boost::hash_combine(seed, hash(s.pieces(king_c)));
                if constexpr (rules_t<State>::is_restricted_king_move) {
                        for (auto const c : {color::black, color::white}) {
                                boost::hash_combine(seed, static_cast<std::size_t>(s.pushed_king().index(c)));
                                boost::hash_combine(seed, s.pushed_king().count(c));
                        }
                }
                return seed;
        }
};

inline constexpr auto entries_per_set = 4UZ;

// Keeps the deepest results of the states that share a set.
template<class State>
using cache = hash::set_associative_cache<State, ludi::tree::transposition, entries_per_set, hash::EmptyOldMin<hash::Shallowest>, extract::UpperBits, state_hash>;

// Lends a cache to a search, which owns the table it is given.
template<class State>
class table_ref
{
        cache<State>* m_cache;

public:
        [[nodiscard]] explicit table_ref(cache<State>* c) noexcept
                : m_cache(c)
        {}

        [[nodiscard]] auto find(State const& s) const
                -> ludi::tree::transposition const*
        {
                return m_cache->find(s);
        }

        void insert(State const& s, ludi::tree::transposition const& t)
        {
                m_cache->insert(s, t);
        }
};

} // namespace ludi::dctl::detail::search

#endif // LUDI_DCTL_DETAIL_SEARCH_TABLE_HPP
