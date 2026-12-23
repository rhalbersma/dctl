//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_UTIL_HASH_DUAL_MAP_HPP
#define LUDI_DCTL_UTIL_HASH_DUAL_MAP_HPP

#include <ludi/dctl/detail/util/hash/extract.hpp>
#include <ludi/dctl/detail/util/hash/map.hpp>
#include <ludi/dctl/detail/util/hash/replace.hpp>
#include <array>   // array
#include <cstddef> // size_t

namespace ludi::dctl::hash {

template<
        class Key,
        class T,
        std::size_t N,
        class Tag,
        class Parity    = extract::ActivePlayer,
        class Container = set_associative_cache<Key, T, N, EmptyOldMin<Smallest>, Tag>>
struct dual_set_associative_cache
{
private:
        using map_type             = Container;
        using size_type            = map_type::size_type;
        using iterator             = map_type::iterator;
        using const_iterator       = map_type::const_iterator;
        using mapped_pointer       = map_type::mapped_pointer;
        using const_mapped_pointer = map_type::const_mapped_pointer;

        std::array<map_type, 2> map_;

public:
        explicit dual_set_associative_cache(size_type sz)
        {
                resize(sz);
        }

        dual_set_associative_cache()
        {
                resize(2);
        }

        // capacity

        [[nodiscard]] auto empty() const -> bool
        {
                return map_[0].empty() and map_[1].empty();
        }

        auto size() const -> size_type
        {
                return map_[0].size() + map_[1].size();
        }

        auto max_size() const -> size_type
        {
                return map_[0].max_size() + map_[1].max_size();
        }

        auto capacity() const -> size_type
        {
                return map_[0].capacity() + map_[1].capacity();
        }

        // modifiers

        auto clear()
        {
                map_[0].clear();
                map_[1].clear();
        }

        auto resize(size_type sz)
        {
                map_[0].resize(sz >> 1);
                map_[1].resize(sz >> 1);
        }

        auto insert(Key const& key, T const& value)
        {
                /*return*/ map_[Parity{}(key)].insert(key, value);
        }

        // lookup

        auto find(Key const& key)
        {
                return map_[Parity{}(key)].find(key);
        }

        auto find(Key const& key) const
        {
                return map_[Parity{}(key)].find(key);
        }
};

} // namespace ludi::dctl::hash

#endif // LUDI_DCTL_UTIL_HASH_DUAL_MAP_HPP
