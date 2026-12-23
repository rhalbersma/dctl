//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_TRANSITION_RAII_HPP
#define LUDI_DCTL_DETAIL_TRANSITION_RAII_HPP

#include <ludi/dctl/detail/state/piece.hpp>      // pawn, king
#include <ludi/dctl/detail/util/type_traits.hpp> // rules_t
#include <cassert>                               // assert
#include <cstddef>                               // size_t

namespace ludi::dctl::raii {

template<class Builder>
class lift
{
        Builder& m_builder;
        index_t<Builder> const m_square;

public:
        constexpr ~lift() noexcept
        {
                m_builder.drop(m_square);
        }

        constexpr lift(index_t<Builder> const sq, Builder& b)
                : m_builder{b}
                , m_square{sq}
        {
                m_builder.lift(m_square);
        }
};

template<class Builder>
class capture
{
        Builder& m_builder;
        index_t<Builder> const m_square;

public:
        constexpr ~capture() noexcept
        {
                m_builder.release(m_square);
        }

        constexpr capture(index_t<Builder> const sq, Builder& b)
                : m_builder{b}
                , m_square{sq}
        {
                m_builder.capture(m_square);
        }
};

template<class Builder>
class king_targets
{
        Builder& m_builder;

public:
        ~king_targets() = default;

        constexpr ~king_targets() noexcept
                requires rules_t<Builder>::is_superior_rank_jump
        {
                m_builder.toggle_king_targets();
        }

        explicit constexpr king_targets(Builder& b)
                : m_builder(b)
        {
                if constexpr (rules_t<Builder>::is_superior_rank_jump) {
                        m_builder.toggle_king_targets();
                }
        }
};

template<class Builder>
class promotion
{
        Builder& m_builder;

public:
        constexpr ~promotion() noexcept
        {
                assert(m_builder.with() == piece::pawn);
                assert(m_builder.into() == piece::king);
                m_builder.into(piece::pawn);
        }

        explicit constexpr promotion(Builder& b) noexcept
                : m_builder(b)
        {
                assert(m_builder.with() == piece::pawn);
                assert(m_builder.into() == piece::pawn);
                m_builder.into(piece::king);
        }
};

template<class Builder>
class Visit
{
        Builder& m_builder;

public:
        constexpr ~Visit()
        {
                m_builder.leave();
        }

        constexpr Visit(Builder& b, index_t<Builder> sq)
                : m_builder(b)
        {
                m_builder.visit(sq);
        }
};

} // namespace ludi::dctl::raii

#endif // LUDI_DCTL_DETAIL_TRANSITION_RAII_HPP
