//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <dctl/util/type_traits.hpp>       // set_t
#include <core/board/sequence.hpp>         // BoardSequence
#include <dctl/core/board/basic_board.hpp> // basic_board
#include <dctl/core/board/board.hpp>       // board
#include <dctl/core/board/mask.hpp>        // basic_mask
#include <dctl/core/rules/type_traits.hpp> // is_empty, is_pushable, is_jumpable, invert
#include <dctl/core/state/color.hpp>
#include <boost/test/unit_test.hpp>                   // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE
#include <tabula/played.hpp>                          // played
#include <tabula/rect.hpp>                            // rect
#include <xstd/bits/bit_algorithm/bit_intersects.hpp> // bit_intersects
#include <algorithm>                                  // all_of
#include <iterator>                                   // ssize
#include <numeric>                                    // accumulate
#include <ranges>                                     // iota

namespace {

BOOST_AUTO_TEST_SUITE(BoardTraits)

using namespace dctl::core;

BOOST_AUTO_TEST_CASE(IsEmpty)
{
        static_assert(is_placeable_v<basic_board<board{.region = tabula::rect(1, 1)}>>);
        static_assert(is_placeable_v<basic_board<board{.region = tabula::rect(2, 1), .played = tabula::played::odd}>>);
        static_assert(is_placeable_v<basic_board<board{.region = tabula::rect(1, 2), .played = tabula::played::odd}>>);
}

BOOST_AUTO_TEST_CASE(IsPushable)
{
        static_assert(not is_pushable_v<basic_board<board{.region = tabula::rect(1, 1)}>>);
        static_assert(not is_pushable_v<basic_board<board{.region = tabula::rect(2, 1)}>>);
        static_assert(not is_pushable_v<basic_board<board{.region = tabula::rect(1, 2)}>>);
        static_assert(is_pushable_v<basic_board<board{.region = tabula::rect(2, 2)}>>);
}

BOOST_AUTO_TEST_CASE(IsJumpable)
{
        static_assert(not is_jumpable_v<basic_board<board{.region = tabula::rect(2, 2)}>>);
        static_assert(not is_jumpable_v<basic_board<board{.region = tabula::rect(3, 2)}>>);
        static_assert(not is_jumpable_v<basic_board<board{.region = tabula::rect(2, 3)}>>);
        static_assert(not is_jumpable_v<basic_board<board{.region = tabula::rect(3, 3), .played = tabula::played::odd}>>);
        static_assert(is_jumpable_v<basic_board<board{.region = tabula::rect(3, 3)}>>);
        static_assert(is_jumpable_v<basic_board<board{.region = tabula::rect(4, 3), .played = tabula::played::odd}>>);
        static_assert(is_jumpable_v<basic_board<board{.region = tabula::rect(3, 4), .played = tabula::played::odd}>>);
}

BOOST_AUTO_TEST_CASE_TEMPLATE(IsRegular, T, BoardSequence)
{
        static_assert(is_placeable_v<T>);
        static_assert(is_pushable_v<T>);
        static_assert(is_jumpable_v<T>);
}

BOOST_AUTO_TEST_CASE_TEMPLATE(SquaresCountEqualsBoardSize, T, BoardSequence)
{
        using mask_type = basic_mask<T>;
        BOOST_CHECK_EQUAL(std::ssize(mask_type::squares), T::size);
}

BOOST_AUTO_TEST_CASE_TEMPLATE(ColumnsEquivalencePartitionSquares, T, BoardSequence)
{
        auto const files = std::views::iota(0, T::width);
        using mask_type  = basic_mask<T>;

        BOOST_CHECK(
                std::ranges::all_of(files, [=](auto i) {
                        return mask_type::file(black_c, i) == mask_type::file(white_c, T::width - 1 - i);
                })
        );

        BOOST_CHECK(
                std::ranges::all_of(files, [=](auto i) {
                        return std::ranges::all_of(files, [=](auto j) {
                                return i == j ? true : not xstd::ranges::bit_intersects(mask_type::file(white_c, i), mask_type::file(white_c, j));
                        });
                })
        );

        BOOST_CHECK(
                std::accumulate(files.begin(), files.end(), set_t<mask_type>{}, [](auto result, auto i) {
                        return result ^ mask_type::file(white_c, i);
                }) == mask_type::squares
        );
}

BOOST_AUTO_TEST_CASE_TEMPLATE(RowsEquivalencePartitionSquares, T, BoardSequence)
{
        auto const rows = std::views::iota(0, T::height);
        using mask_type = basic_mask<T>;

        BOOST_CHECK(
                std::ranges::all_of(rows, [=](auto i) {
                        return mask_type::rank(black_c, i) == mask_type::rank(white_c, T::height - 1 - i);
                })
        );

        BOOST_CHECK(
                std::ranges::all_of(rows, [=](auto i) {
                        return std::ranges::all_of(rows, [=](auto j) {
                                return i == j ? true : not xstd::ranges::bit_intersects(mask_type::rank(white_c, i), mask_type::rank(white_c, j));
                        });
                })
        );

        BOOST_CHECK(
                std::accumulate(rows.begin(), rows.end(), set_t<mask_type>{}, [](auto result, auto i) {
                        return result ^ mask_type::rank(white_c, i);
                }) == mask_type::squares
        );
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
