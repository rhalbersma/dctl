//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <perft/fixture.hpp>
#include <ludi/dctl.hpp>
#include <boost/test/unit_test.hpp>
#include <algorithm>   // find_if
#include <array>       // array
#include <cstdint>     // uint64_t
#include <string_view> // string_view

using namespace ludi::dctl;

namespace {

// Italian rules with one rule changed, on the checkers board.
constexpr auto italian_with = [](auto change) -> variant {
        auto r = rule_sets::italian;
        change(r);
        return variant{.rules = r, .board = boards::checkers};
};

constexpr auto italian_08x08 = italian_with([](rules&) -> void {}); // N

// Precedence (6.6 to 6.9), by the number of pieces captured (N), capturing with a king (Q), the number of kings captured
// (D) and the order in which kings are captured (V).
using enum precedence_criterion;
constexpr auto no_modality          = italian_with([](rules& r) -> void { r.precedence = {quantity, regality, priority}; });           // noR2
constexpr auto no_ordering          = italian_with([](rules& r) -> void { r.precedence = {quantity, modality, regality}; });           // noR4
constexpr auto no_contents_ordering = italian_with([](rules& r) -> void { r.precedence = {quantity, modality}; });                     // noR3R4
constexpr auto first_king_ordering  = italian_with([](rules& r) -> void { r.precedence = {quantity, modality, regality, rapidity}; }); // A

constexpr auto occupied_origin   = italian_with([](rules& r) -> void { r.is_occupied_origin = true; });     // orig
constexpr auto passing_promotion = italian_with([](rules& r) -> void { r.is_passing_promotion = true; });   // promo
constexpr auto men_capture_kings = italian_with([](rules& r) -> void { r.is_superior_rank_jump = false; }); // menK

BOOST_AUTO_TEST_SUITE(PerftItalianVariants)

// Perft from the initial position at depths 10 to 13, by Jacopo D'Abundo, his table as he wrote it:
// https://github.com/Jacopo888/italian-draughts-proof/blob/main/docs/PERFT_COMPARISON_GILBERT.md
// Each variant changes one Italian rule (N): these are robustness checks, not variants anyone proposes for play. P counts
// the distinct resulting positions (drop duplicates), S every legal capture sequence (keep duplicates).
struct row
{
        std::string_view variant_name;
        std::string_view convention;
        std::array<std::uint64_t, 4> leafs;
};

constexpr auto table = std::array{
        row{.variant_name = "Gilbert", .convention = "?", .leafs = {17'761'384, 81'647'058, 367'917'147, 1'655'269'811}},
        row{.variant_name = "N", .convention = "P", .leafs = {17'761'384, 81'647'058, 367'911'475, 1'655'211'086}},
        row{.variant_name = "N", .convention = "S", .leafs = {17'761'384, 81'647'058, 367'917'147, 1'655'269'811}},
        row{.variant_name = "A", .convention = "P", .leafs = {17'761'384, 81'647'058, 367'911'475, 1'655'211'086}},
        row{.variant_name = "A", .convention = "S", .leafs = {17'761'384, 81'647'058, 367'917'147, 1'655'269'811}},
        row{.variant_name = "noR4", .convention = "P", .leafs = {17'761'384, 81'647'058, 367'911'475, 1'655'211'086}},
        row{.variant_name = "noR4", .convention = "S", .leafs = {17'761'384, 81'647'058, 367'917'147, 1'655'269'811}},
        row{.variant_name = "noR3R4", .convention = "P", .leafs = {17'761'384, 81'647'058, 367'911'475, 1'655'211'086}},
        row{.variant_name = "noR3R4", .convention = "S", .leafs = {17'761'384, 81'647'058, 367'917'147, 1'655'269'811}},
        row{.variant_name = "noR2", .convention = "P", .leafs = {17'762'883, 81'659'264, 368'071'546, 1'656'447'911}},
        row{.variant_name = "noR2", .convention = "S", .leafs = {17'762'883, 81'659'264, 368'077'218, 1'656'506'636}},
        row{.variant_name = "orig", .convention = "P", .leafs = {17'761'384, 81'647'058, 367'917'089, 1'655'255'937}},
        row{.variant_name = "orig", .convention = "S", .leafs = {17'761'384, 81'647'058, 367'917'089, 1'655'255'937}},
        row{.variant_name = "promo", .convention = "P", .leafs = {17'761'173, 81'629'411, 368'063'413, 1'657'349'791}},
        row{.variant_name = "promo", .convention = "S", .leafs = {17'762'091, 81'639'740, 368'160'356, 1'658'119'483}},
        row{.variant_name = "menK", .convention = "P", .leafs = {17'761'272, 81'617'103, 367'614'203, 1'651'426'779}},
        row{.variant_name = "menK", .convention = "S", .leafs = {17'761'272, 81'617'103, 367'619'875, 1'651'485'489}},
};

// The depth of the first column.
constexpr auto first_depth = 10;

// NOLINTBEGIN(readability-redundant-parentheses): clang-tidy 23 reads a class-type template parameter as parenthesized

// The perft of every row of the variant, by the row's convention.
template<variant const& V>
void test(std::string_view name)
{
        auto const state = basic_state<V>::initial();
        auto num_rows    = 0;
        for (auto const& [variant_name, convention, leafs] : table) {
                if (variant_name != name) {
                        continue;
                }
                if (convention == "P") {
                        perft_suite::check(basic_successor<V, drop_duplicates_tag>{}, state, leafs, first_depth);
                } else if (convention == "S") {
                        perft_suite::check(basic_successor<V, keep_duplicates_tag>{}, state, leafs, first_depth);
                } else {
                        BOOST_FAIL("unknown convention " << convention);
                }
                ++num_rows;
        }
        BOOST_CHECK_EQUAL(num_rows, 2);
}

// NOLINTEND(readability-redundant-parentheses)

// Gilbert's numbers are Italian's by capture sequences.
BOOST_AUTO_TEST_CASE(Gilbert)
{
        auto const leafs = [](std::string_view name, std::string_view convention) -> auto const& {
                return std::ranges::find_if(table, [&](row const& r) -> bool { return r.variant_name == name and r.convention == convention; })->leafs;
        };
        BOOST_CHECK(leafs("Gilbert", "?") == leafs("N", "S"));
}

BOOST_AUTO_TEST_CASE(N)
{
        test<italian_08x08>("N");
}

BOOST_AUTO_TEST_CASE(A)
{
        test<first_king_ordering>("A");
}

BOOST_AUTO_TEST_CASE(NoR4)
{
        test<no_ordering>("noR4");
}

BOOST_AUTO_TEST_CASE(NoR3R4)
{
        test<no_contents_ordering>("noR3R4");
}

BOOST_AUTO_TEST_CASE(NoR2)
{
        test<no_modality>("noR2");
}

BOOST_AUTO_TEST_CASE(Orig)
{
        test<occupied_origin>("orig");
}

BOOST_AUTO_TEST_CASE(Promo)
{
        test<passing_promotion>("promo");
}

BOOST_AUTO_TEST_CASE(MenK)
{
        test<men_capture_kings>("menK");
}

BOOST_AUTO_TEST_SUITE_END()

} // namespace
