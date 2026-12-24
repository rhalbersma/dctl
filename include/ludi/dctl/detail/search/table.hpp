//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_SEARCH_TABLE_HPP
#define LUDI_DCTL_DETAIL_SEARCH_TABLE_HPP

#include <ludi/dctl/detail/state/hash.hpp>        // IWYU pragma: keep; tag_invoke
#include <ludi/dctl/detail/util/hash/map.hpp>     // set_associative_cache
#include <ludi/dctl/detail/util/hash/replace.hpp> // EmptyOldMin, Shallowest
#include <ludi/tree/search/transposition.hpp>     // transposition
#include <xstd/misc/functional/hash.hpp>          // hash
#include <xstd/misc/functional/hash2_combine.hpp> // hash2_combine
#include <cstdint>                                // uint64_t

namespace ludi::dctl::detail::search {

inline constexpr auto entries_per_set = 4UZ;

using cache = hash::set_associative_cache<ludi::tree::transposition, entries_per_set, hash::EmptyOldMin<hash::Shallowest>>;

// A state is a few words, which take no longer to hash than what an action changes in them.
template<class State>
using state_hash = xstd::hash<State, xstd::hash2_combine>;

// The search owns its table, so a cache that outlives a search is lent to it.
class table_ref
{
        cache* m_cache;

public:
        [[nodiscard]] explicit table_ref(cache* c) noexcept
                : m_cache(c)
        {}

        [[nodiscard]] auto find(std::uint64_t hash) const
                -> ludi::tree::transposition const*
        {
                return m_cache->find(hash);
        }

        void insert(std::uint64_t hash, ludi::tree::transposition const& t)
        {
                m_cache->insert(hash, t);
        }
};

} // namespace ludi::dctl::detail::search

#endif // LUDI_DCTL_DETAIL_SEARCH_TABLE_HPP
