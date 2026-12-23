//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <algo/traversal/fixture.hpp>
#include <ludi/dctl.hpp>
#include <boost/test/unit_test.hpp>
#include <cstddef> // size_t
#include <map>     // map
#include <string>  // string
#include <tuple>   // make_tuple
#include <utility> // pair
#include <vector>  // vector

using namespace ludi::dctl::algo;
using namespace ludi::dctl;

namespace {

// Italian rules with one rule changed, on the checkers board.
constexpr auto italian_with = [](auto change) {
        auto r = rule_sets::italian;
        change(r);
        return variant{.rules = r, .board = boards::checkers};
};

inline constexpr auto italian_08x08 = italian_with([](rules&) {}); // N

// Precedence (6.6 to 6.9), by the number of pieces captured (N), capturing with a king (Q), the number of kings captured
// (D) and the order in which kings are captured (V): noR2, noR4 and noR3R4.
inline constexpr auto no_modality          = italian_with([](rules& r) { r.is_modality_precedence = false; });
inline constexpr auto no_ordering          = italian_with([](rules& r) { r.is_ordering_precedence = false; });
inline constexpr auto no_contents_ordering = italian_with([](rules& r) { r.is_contents_precedence = r.is_ordering_precedence = false; });

// A: the ordering decided by the first captured king alone. Its rules state Italian's precedence, so only its jump
// separator, which the move generator does not read, tells it apart.
inline constexpr auto first_king_ordering = italian_with([](rules& r) { r.jumpsep = ':'; });

inline constexpr auto occupied_origin   = italian_with([](rules& r) { r.is_occupied_origin = true; });     // orig
inline constexpr auto passing_promotion = italian_with([](rules& r) { r.is_passing_promotion = true; });   // promo
inline constexpr auto men_capture_kings = italian_with([](rules& r) { r.is_superior_rank_jump = false; }); // menK

} // namespace

namespace ludi::dctl {

template<>
inline constexpr auto precedence_key<no_modality.rules> = [](auto const& a) {
        return std::make_tuple(a.num_captured_pieces(), a.num_captured_kings(), a.piece_order());
};

template<>
inline constexpr auto precedence_key<no_ordering.rules> = [](auto const& a) {
        return std::make_tuple(a.num_captured_pieces(), a.is_with_king(), a.num_captured_kings());
};

template<>
inline constexpr auto precedence_key<no_contents_ordering.rules> = [](auto const& a) {
        return std::make_tuple(a.num_captured_pieces(), a.is_with_king());
};

// The piece order holds max_size() - 1 - n for the n-th captured piece that is a king, so its largest element is the
// first captured king's, and the larger it is, the sooner that king was captured.
template<>
inline constexpr auto precedence_key<first_king_ordering.rules> = [](auto const& a) {
        auto const& order = a.piece_order();
        auto const first  = order.empty() ? 0UZ : static_cast<std::size_t>(order.front());
        return std::make_tuple(a.num_captured_pieces(), a.is_with_king(), a.num_captured_kings(), first);
};

} // namespace ludi::dctl

BOOST_AUTO_TEST_SUITE(TraversalItalianVariants)

// Perft from the initial position at depths 10 to 13, by Jacopo D'Abundo, his table as he wrote it:
// https://github.com/Jacopo888/italian-draughts-proof/blob/main/docs/PERFT_COMPARISON_GILBERT.md
// Each variant changes one Italian rule (N): these are robustness checks, not variants anyone proposes for play. P counts
// the distinct resulting positions (drop duplicates), S every legal capture sequence (keep duplicates).
auto const table = std::map<std::pair<std::string, std::string>, std::vector<std::size_t>>{
        {{"Gilbert", "?"}, {17'761'384, 81'647'058, 367'917'147, 1'655'269'811}},
        {{"N", "P"}, {17'761'384, 81'647'058, 367'911'475, 1'655'211'086}},
        {{"N", "S"}, {17'761'384, 81'647'058, 367'917'147, 1'655'269'811}},
        {{"A", "P"}, {17'761'384, 81'647'058, 367'911'475, 1'655'211'086}},
        {{"A", "S"}, {17'761'384, 81'647'058, 367'917'147, 1'655'269'811}},
        {{"noR4", "P"}, {17'761'384, 81'647'058, 367'911'475, 1'655'211'086}},
        {{"noR4", "S"}, {17'761'384, 81'647'058, 367'917'147, 1'655'269'811}},
        {{"noR3R4", "P"}, {17'761'384, 81'647'058, 367'911'475, 1'655'211'086}},
        {{"noR3R4", "S"}, {17'761'384, 81'647'058, 367'917'147, 1'655'269'811}},
        {{"noR2", "P"}, {17'762'883, 81'659'264, 368'071'546, 1'656'447'911}},
        {{"noR2", "S"}, {17'762'883, 81'659'264, 368'077'218, 1'656'506'636}},
        {{"orig", "P"}, {17'761'384, 81'647'058, 367'917'089, 1'655'255'937}},
        {{"orig", "S"}, {17'761'384, 81'647'058, 367'917'089, 1'655'255'937}},
        {{"promo", "P"}, {17'761'173, 81'629'411, 368'063'413, 1'657'349'791}},
        {{"promo", "S"}, {17'762'091, 81'639'740, 368'160'356, 1'658'119'483}},
        {{"menK", "P"}, {17'761'272, 81'617'103, 367'614'203, 1'651'426'779}},
        {{"menK", "S"}, {17'761'272, 81'617'103, 367'619'875, 1'651'485'489}},
};

// The perft of every row of the variant, by the row's convention.
template<variant const& V>
void test(std::string const& name)
{
        auto const state = basic_state<V>::initial();
        auto num_rows    = 0;
        for (auto const& [key, leafs] : table) {
                auto const& [variant_name, convention] = key;
                if (variant_name != name) {
                        continue;
                }
                if (convention == "P") {
                        traversal::test(basic_successor<V, drop_duplicates_tag>{}, state, leafs, 10);
                } else if (convention == "S") {
                        traversal::test(basic_successor<V, keep_duplicates_tag>{}, state, leafs, 10);
                } else {
                        BOOST_FAIL("unknown convention " + convention);
                }
                ++num_rows;
        }
        BOOST_CHECK_EQUAL(num_rows, 2);
}

// Gilbert's numbers are Italian's by capture sequences.
BOOST_AUTO_TEST_CASE(Gilbert)
{
        BOOST_CHECK(table.at({"Gilbert", "?"}) == table.at({"N", "S"}));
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
