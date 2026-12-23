//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_SEARCH_TABLE_HPP
#define LUDI_DCTL_DETAIL_SEARCH_TABLE_HPP

#include <ludi/dctl/detail/state/hash.hpp>             // IWYU pragma: keep; tag_invoke
#include <ludi/dctl/detail/util/hash/combine_hash.hpp> // combine_hash
#include <ludi/dctl/detail/util/hash/extract.hpp>      // UpperBits
#include <ludi/dctl/detail/util/hash/map.hpp>          // set_associative_cache
#include <ludi/dctl/detail/util/hash/replace.hpp>      // EmptyOldMin, Shallowest
#include <ludi/tree/search/transposition.hpp>          // transposition
#include <xstd/misc/functional/hash.hpp>               // hash

namespace ludi::dctl::detail::search {

inline constexpr auto entries_per_set = 4UZ;

// Keeps the deepest results of the states that share a set.
template<class State>
using cache = hash::set_associative_cache<State, ludi::tree::transposition, entries_per_set, hash::EmptyOldMin<hash::Shallowest>, extract::UpperBits, xstd::hash<State, hash::combine_hash>>;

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
