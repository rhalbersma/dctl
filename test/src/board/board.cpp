//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <board/sequence.hpp>             // BoardSequence
#include <ludi/dctl/board/mask.hpp>       // basic_mask
#include <ludi/dctl/util/type_traits.hpp> // index_t, set_t
#include <ludi/geom/labels/numeric.hpp>   // from_numeric, to_numeric
#include <ludi/geom/square.hpp>           // square
#include <boost/test/unit_test.hpp>       // BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <ranges>                         // iota

namespace {

using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(TestBoard)

// Every square number names one of the board's squares, and they name them all.
BOOST_AUTO_TEST_CASE_TEMPLATE(SquareNumbersIndexEverySquare, T, BoardSequence)
{
        using mask_type = basic_mask<T>;
        auto numbered   = set_t<mask_type>{};
        for (auto const n : std::views::iota(1UZ, T::squares() + 1)) {
                auto const i = index_t<mask_type>(ludi::geom::from_numeric(T::spec, n));
                BOOST_CHECK(mask_type::squares.contains(i));
                BOOST_CHECK_EQUAL(ludi::geom::to_numeric(T::spec, static_cast<ludi::geom::square>(i)), n);
                numbered.insert(i);
        }
        BOOST_CHECK(numbered == mask_type::squares);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
