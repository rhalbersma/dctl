//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/util/type_traits.hpp>  // set_t
#include <board/sequence.hpp>              // BoardSequence
#include <ludi/dctl/board/basic_board.hpp> // basic_board
#include <ludi/dctl/board/board.hpp>       // board
#include <ludi/dctl/board/mask.hpp>        // basic_mask
#include <ludi/dctl/rules/type_traits.hpp>
#include <ludi/dctl/state/color.hpp>
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE
#include <ludi/geom/played.hpp>     // played
#include <ludi/geom/rect.hpp>       // rect
#include <algorithm>                // all_of
#include <iterator>                 // ssize
#include <numeric>                  // accumulate
#include <ranges>                   // distance, iota

namespace {

BOOST_AUTO_TEST_SUITE(BoardTraits)

using namespace ludi::dctl;

BOOST_AUTO_TEST_CASE(IsEmpty)
{
        static_assert(is_placeable_v<basic_board<board{.region = ludi::geom::rect(1, 1)}>>);
        static_assert(is_placeable_v<basic_board<board{.region = ludi::geom::rect(2, 1), .played = ludi::geom::played::odd}>>);
        static_assert(is_placeable_v<basic_board<board{.region = ludi::geom::rect(1, 2), .played = ludi::geom::played::odd}>>);
}

BOOST_AUTO_TEST_CASE(IsPushable)
{
        static_assert(not is_pushable_v<basic_board<board{.region = ludi::geom::rect(1, 1)}>>);
        static_assert(not is_pushable_v<basic_board<board{.region = ludi::geom::rect(2, 1)}>>);
        static_assert(not is_pushable_v<basic_board<board{.region = ludi::geom::rect(1, 2)}>>);
        static_assert(is_pushable_v<basic_board<board{.region = ludi::geom::rect(2, 2)}>>);
}

BOOST_AUTO_TEST_CASE(IsJumpable)
{
        static_assert(not is_jumpable_v<basic_board<board{.region = ludi::geom::rect(2, 2)}>>);
        static_assert(not is_jumpable_v<basic_board<board{.region = ludi::geom::rect(3, 2)}>>);
        static_assert(not is_jumpable_v<basic_board<board{.region = ludi::geom::rect(2, 3)}>>);
        static_assert(not is_jumpable_v<basic_board<board{.region = ludi::geom::rect(3, 3), .played = ludi::geom::played::odd}>>);
        static_assert(is_jumpable_v<basic_board<board{.region = ludi::geom::rect(3, 3)}>>);
        static_assert(is_jumpable_v<basic_board<board{.region = ludi::geom::rect(4, 3), .played = ludi::geom::played::odd}>>);
        static_assert(is_jumpable_v<basic_board<board{.region = ludi::geom::rect(3, 4), .played = ludi::geom::played::odd}>>);
}

BOOST_AUTO_TEST_CASE_TEMPLATE(IsRegular, T, BoardSequence)
{
        static_assert(is_placeable_v<T>);
        static_assert(is_pushable_v<T>);
        static_assert(is_jumpable_v<T>);
}

BOOST_AUTO_TEST_CASE_TEMPLATE(MainDiagonalOfASquareBoardGoesFromCornerToCorner, T, BoardSequence)
{
        if constexpr (T::width == T::height and T::width % 2 == 0) {
                static_assert(std::ranges::distance(basic_mask<T>::main_diagonal) == T::width);
        }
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
                                return i == j ? true : (mask_type::file(white_c, i) & mask_type::file(white_c, j)).empty();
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
                                return i == j ? true : (mask_type::rank(white_c, i) & mask_type::rank(white_c, j)).empty();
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
