//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_UTIL_HASH_EXTRACT_HPP
#define LUDI_DCTL_UTIL_HASH_EXTRACT_HPP

#include <cstddef>     // size_t
#include <limits>      // digits
#include <type_traits> // is_integral

namespace ludi::dctl::extract {

struct Hash
{
        using result_type = std::size_t;

        template<class Key>
        auto operator()(Key const& key) const
        {
                return key.hash();
        }
};

struct ActivePlayer
{
        template<class Key>
        auto operator()(Key const& key) const
        {
                return key.to_move();
        }
};

struct Material
{
        template<class Key, class Index>
        auto operator()(Key const& key, Index /* index */) const -> auto const&
        {
                return key.material();
        }
};

struct UpperBits
{
        using result_type = std::size_t;

        template<class Key, class Index>
        auto operator()(Key const& /* key */, Index index) const
        {
                static_assert(std::is_integral_v<Index>, "Bitwise shift only applicable to integral types.");
                static_assert(std::is_integral_v<result_type>, "Bitwise shift only applicable to integral types.");
                static_assert(sizeof(result_type) <= sizeof(Index), "Key can!be of larger type than the hash.");

                return static_cast<result_type>(index >> (std::numeric_limits<Index>::digits - std::numeric_limits<result_type>::digits));
        }
};

} // namespace ludi::dctl::extract

#endif // LUDI_DCTL_UTIL_HASH_EXTRACT_HPP
