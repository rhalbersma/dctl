//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_UTIL_HASH_COMBINE_HASH_HPP
#define LUDI_DCTL_DETAIL_UTIL_HASH_COMBINE_HASH_HPP

#include <boost/container_hash/hash.hpp> // hash_combine
#include <bit>                           // byteswap, endian
#include <cstddef>                       // size_t
#include <cstdint>                       // uint64_t
#include <cstring>                       // memcpy

namespace ludi::dctl::hash {

// boost::hash_combine as a Hash2 algorithm, over a message's 64-bit words. On the few words of a state it takes about half
// the time of xxHash, though its result differs with the width of std::size_t. For a table, not to store.
class combine_hash
{
        static constexpr auto word_size = sizeof(std::uint64_t);
        static constexpr auto byte_bits = 8U;

        std::size_t m_seed      = 0;
        std::uint64_t m_tail    = 0; // the bytes since the last whole word
        std::size_t m_tail_size = 0;

public:
        using result_type = std::size_t;

        [[nodiscard]] combine_hash() = default;

        [[nodiscard]] explicit combine_hash(std::uint64_t seed)
        {
                if (seed != 0) {
                        boost::hash_combine(m_seed, seed);
                }
        }

        [[nodiscard]] combine_hash(unsigned char const* p, std::size_t n)
        {
                if (n != 0) {
                        update(p, n);
                        static_cast<void>(result());
                }
        }

        void update(void const* data, std::size_t n)
        {
                auto const* p = static_cast<unsigned char const*>(data);
                if (m_tail_size == 0) {
                        for (; n >= word_size; p += word_size, n -= word_size) {
                                boost::hash_combine(m_seed, read_word(p));
                        }
                }
                for (; n != 0; ++p, --n) {
                        m_tail |= std::uint64_t{*p} << (byte_bits * m_tail_size);
                        if (++m_tail_size == word_size) {
                                boost::hash_combine(m_seed, m_tail);
                                m_tail      = 0;
                                m_tail_size = 0;
                        }
                }
        }

        // The last word holds the bytes left, seven at most, and in its highest byte their number.
        [[nodiscard]] auto result()
                -> result_type
        {
                boost::hash_combine(m_seed, m_tail | (std::uint64_t{m_tail_size} << (byte_bits * (word_size - 1))));
                m_tail      = 0;
                m_tail_size = 0;
                return m_seed;
        }

private:
        [[nodiscard]] static auto read_word(unsigned char const* p) noexcept
                -> std::uint64_t
        {
                auto w = std::uint64_t{};
                std::memcpy(&w, p, word_size);
                if constexpr (std::endian::native == std::endian::big) {
                        w = std::byteswap(w);
                }
                return w;
        }
};

} // namespace ludi::dctl::hash

#endif // LUDI_DCTL_DETAIL_UTIL_HASH_COMBINE_HASH_HPP
