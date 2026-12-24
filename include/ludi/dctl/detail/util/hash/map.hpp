//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_UTIL_HASH_MAP_HPP
#define LUDI_DCTL_DETAIL_UTIL_HASH_MAP_HPP

#include <ludi/dctl/detail/util/units.hpp>
#include <algorithm> // ranges::find
#include <array>     // array
#include <bit>       // has_single_bit
#include <cassert>   // assert
#include <cstddef>   // size_t
#include <cstdint>   // uint64_t
#include <utility>   // pair
#include <vector>    // vector

namespace ludi::dctl::hash {

// Keeps a value by a 64-bit hash, which names both the set the value goes to and the value within its set.
template<class T, std::size_t N, class Replace>
class set_associative_cache
{
public:
        using key_type        = std::uint64_t;
        using value_type      = std::pair<key_type, T>;
        using mapped_type     = T;
        using reference       = value_type&;
        using const_reference = value_type const&;

        using size_type            = std::vector<value_type>::size_type;
        using differrence_type     = std::vector<value_type>::difference_type;
        using mapped_pointer       = mapped_type*;
        using const_mapped_pointer = mapped_type const*;

private:
        using set_type = std::array<value_type, N>;
        // DISABLE to get MSVC to compile
        // static_assert(sizeof(set_type) == 64, "non-aligned hash table");

        std::vector<set_type> data_;
        size_type size_;

public:
        explicit set_associative_cache(size_type sz)
        {
                resize(sz);
        }

        set_associative_cache()
        {
                constexpr auto default_size = 64_KiB;
                resize(default_size);
        }

        [[nodiscard]] auto size() const noexcept
        {
                return size_;
        }

        [[nodiscard]] auto max_size() const noexcept
        {
                return max_set_count() * N;
        }

        // The number of sets is a power of two, so that a hash is mapped to a set by its low bits.
        auto resize(size_type sz)
        {
                assert(std::has_single_bit(sz));
                data_.resize(sz);
                clear();
        }

        [[nodiscard]] auto capacity() const noexcept
        {
                return set_count() * N;
        }

        [[nodiscard]] auto empty() const noexcept
        {
                return size() == 0;
        }

        auto clear()
        {
                for (auto& b : data_) {
                        b.fill(value_type{key_type{0}, mapped_type{}});
                }
                size_ = 0;
        }

        auto insert(key_type hash, T const& t)
        {
                auto& set = data_[index(hash)];
                size_ += Replace{}(set.begin(), set.end(), value_type(hash, t));
        }

        [[nodiscard]] auto find(key_type hash) const
                -> T const*
        {
                auto const& set = data_[index(hash)];
                auto const it   = std::ranges::find(set, hash, &value_type::first);
                return it != set.end() ? &it->second : nullptr;
        }

private:
        [[nodiscard]] auto set_count() const noexcept
        {
                return data_.size();
        }

        [[nodiscard]] auto max_set_count() const noexcept
        {
                return data_.max_size();
        }

        [[nodiscard]] auto index(key_type hash) const noexcept
        {
                return static_cast<size_type>(hash) & (set_count() - 1); // % set_count()
        }
};

} // namespace ludi::dctl::hash

#endif // LUDI_DCTL_DETAIL_UTIL_HASH_MAP_HPP
