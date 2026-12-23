//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/board/direction.hpp>          // direction, direction_set
#include <ludi/dctl/detail/transition/unroll.hpp> // any_of, any_of_all, for_each
#include <boost/test/unit_test.hpp>               // BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_AUTO_TEST_CASE, BOOST_CHECK

namespace {

using namespace ludi::dctl;

BOOST_AUTO_TEST_SUITE(Unroll)

constexpr auto diagonals = direction_set{direction::NE, direction::NW, direction::SW, direction::SE};

BOOST_AUTO_TEST_CASE(ForEachVisitsEachDirectionInOrderAsAConstant)
{
        constexpr auto visited = [] -> direction_set {
                direction_set result;
                detail::for_each<diagonals>([&](auto dir) -> void {
                        constexpr direction d = decltype(dir)::value;
                        result.push_back(d);
                });
                return result;
        }();
        static_assert(visited == diagonals);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(AnyOfStopsAtTheFirstDirectionThatHolds)
{
        constexpr auto visits = [] -> int {
                auto count                        = 0;
                [[maybe_unused]] auto const found = detail::any_of<diagonals>([&](auto dir) -> bool {
                        ++count;
                        return dir == direction::NW;
                });
                return count;
        }();
        static_assert(visits == 2);
        static_assert(not detail::any_of<diagonals>([](auto dir) -> bool { return dir == direction::N; }));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(AnyOfAllVisitsEveryDirection)
{
        constexpr auto visits = [] -> int {
                auto count                        = 0;
                [[maybe_unused]] auto const found = detail::any_of_all<diagonals>([&](auto dir) -> bool {
                        ++count;
                        return dir == direction::NE;
                });
                return count;
        }();
        static_assert(visits == 4);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
