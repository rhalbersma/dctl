//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_ALGO_SEARCH_ROOT_HPP
#define DCTL_ALGO_SEARCH_ROOT_HPP

#include <dctl/algo/detail/node.hpp>
#include <dctl/algo/detail/search/bound.hpp>
#include <dctl/algo/detail/search/objective.hpp>
#include <dctl/algo/detail/search/ply.hpp>
#include <dctl/algo/detail/search/score.hpp>
#include <dctl/algo/detail/search/transposition.hpp>
#include <dctl/algo/detail/search/variation.hpp>
#include <dctl/detail/action/basic_action.hpp>
#include <dctl/detail/action/ostream.hpp>
#include <dctl/detail/eval/delta.hpp>
#include <dctl/detail/eval/feature.hpp>
#include <dctl/detail/eval/score.hpp>
#include <dctl/detail/eval/weight.hpp>
#include <dctl/detail/state/basic_state.hpp>
#include <dctl/detail/state/ostream.hpp>
#include <dctl/detail/util/hash/extract.hpp>
#include <dctl/detail/util/hash/map.hpp>
#include <dctl/detail/util/hash/replace.hpp>
#include <dctl/detail/util/statistics.hpp>
#include <dctl/detail/util/stopwatch.hpp>
#include <dctl/detail/util/type_traits.hpp> // board_t, rules_t
#include <boost/algorithm/cxx11/iota.hpp>
#include <cassert> // assert
#include <chrono>  // seconds
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <iterator> // back_inserter

namespace dctl::algo::search {

template<
        class State,
        class Objective>
class Root
{
        using node_type = node<State, basic_action<rules_t<State>, board_t<State>>>;

public:
        // typdefs
        enum EntryType
        {
                ZW,
                PV,
        };

        Root() = default;

        auto analyze(auto const& transition, State const& s, int depth) -> int
        {
                auto const n = node_type{s};
                return iterative_deepening(transition, n, depth);
        }

        auto solve(State const& s, int depth) -> int
        {
                return proof_verify(s, depth);
        }

        void resize_hash(std::size_t n)
        {
                TT.resize(n);
        }

        void clear_hash()
        {
                TT.clear();
        }

        void interrupt()
        {
                interrupted_ = true;
        }

        [[nodiscard]] auto is_interrupted() const -> bool
        {
                return interrupted_;
        }

private:
        template<class Transition, class Node>
        auto iterative_deepening(Transition transition, Node const& n, int depth) -> int
        {
                auto score = -infinity();

                Variation pv;
                announce(n.state(), depth);
                statistics_.reset();
                util::Stopwatch stopwatch;
                stopwatch.start_stop();
                for (auto i = 1; i <= depth; i += ROOT_ID_INCREMENT) {
                        auto const alpha = -infinity();
                        auto const beta  = infinity();
                        score            = pvs<PV>(transition, n, alpha, beta, i, 0, pv);
                        insert_pv(transition, n, pv, score);
                        stopwatch.split_reset();
                        report(i, score, stopwatch, transition, n, pv);
                }

                return score;
        }

        template<int NodeType, class Transition, class Node>
        // NOLINTNEXTLINE(readability-function-cognitive-complexity): principal variation search, one function per textbook
        auto pvs(Transition transition, Node const& n, int alpha, int beta, int depth, int ply, Variation& refutation) -> int
        {
                statistics_.collect(ply);

                if (is_interrupted()) {
                        return alpha;
                }

                // -INF <= alpha < beta <= +INF
                assert(-infinity() <= alpha and alpha < beta and beta <= infinity());

                // alpha < beta <= +INF implies alpha <= win_min
                // with equality, any finite score will fail low
                if (alpha == win_min()) {
                        return alpha;
                }

                // -INF <= alpha < beta implies loss_min <= beta
                // with equality, any finite score will fail high
                if (beta == loss_min()) {
                        return beta;
                }

                // alpha < beta implies alpha <= beta - 1,
                // with the strict inequality if and only if is_pv(NodeType)
                assert(is_pv(NodeType) == (alpha < beta - 1));

                // terminal positions
                auto const terminal_value = Objective::value(n.state(), transition);
                if (is_finite(terminal_value)) {
                        if (depth > 0) {
                                auto const type = Bound::type(terminal_value, alpha, beta);
                                TT.insert(n, {terminal_value, type, depth, Transposition::no_move()});
                                if (type == Bound::exact) {
                                        refutation.clear();
                                }
                        }
                        return terminal_value;
                }

                // return evaluation in leaf nodes with valid moves
                if (depth <= 0 or ply >= MAX_PLY) {
                        return eval::score(n.state());
                }

                // TT cut-off for exact win/loss scores or for deep enough heuristic scores
                auto TT_entry = TT.find(n);
                if (TT_entry and (is_mate(TT_entry->value()) or TT_entry->depth() >= depth) and TT_entry->is_cutoff(alpha, beta)) {
                        return TT_entry->value();
                }

                // generate moves
                auto const moves = transition.generate(n.state());
                assert(not moves.empty());

                Order move_order;
                boost::algorithm::iota_n(std::back_inserter(move_order), 0, moves.size()); // generate indices [0, moves.size() - 1]

                // internal iterative deepening (IID)
                if (not(TT_entry and TT_entry->has_move())) {
                        auto const IID_depth = is_pv(NodeType) ? depth - 2 : depth / 2;
                        if (IID_depth > 0) {
                                pvs<NodeType>(transition, n, alpha, beta, IID_depth, ply, refutation);
                                TT_entry = TT.find(n);
                                assert(TT_entry);
                        }
                }

                // move ordering
                if (TT_entry and TT_entry->has_move()) {
                        auto const TT_move = static_cast<std::size_t>(TT_entry->move()) % moves.size();
                        std::swap(move_order[0], move_order[TT_move]);
                }

                // search movesa
                auto const original_alpha = alpha;
                auto best_value           = -infinity();
                auto best_move            = Transposition::no_move();
                int value;

                Variation continuation;

                for (auto const& i : move_order) {
                        auto q = child(n, moves[static_cast<std::size_t>(i)]);

                        // TODO: TT singular extension

                        // TODO: futility pruning

                        if (is_pv(NodeType) and (&i == move_order.data())) {
                                value = -squeeze(pvs<PV>(transition, q, -stretch(beta), -stretch(alpha), depth - 1, ply + 1, continuation));
                        } else {
                                // TODO: late move reductions

                                value = -squeeze(pvs<ZW>(transition, q, -stretch(alpha + 1), -stretch(alpha), depth - 1, ply + 1, continuation));
                                if (is_pv(NodeType) and alpha < value and value < beta) {
                                        value = -squeeze(pvs<PV>(transition, q, -stretch(beta), -stretch(alpha), depth - 1, ply + 1, continuation));
                                }
                        }

                        if (value > best_value) {
                                best_value = value;
                                best_move  = i;
                                if (best_value >= beta) {
                                        break;
                                }
                                if (best_value > alpha) {
                                        alpha = best_value;
                                        // refutation = make_variation(best_move, continuation);
                                        update_variation(refutation, best_move, continuation);
                                }
                        }
                }

                // we must have found a best move with a finite value
                assert(is_finite(best_value));
                assert(best_move != Transposition::no_move());

                auto const type = Bound::type(best_value, original_alpha, beta);
                TT.insert(n, {best_value, type, depth, best_move});
                return best_value;
        }

        void announce(State const& s, int depth)
        {
                std::cout << diag << s;
                std::cout << fen << s << '\n';
                std::cout << "Searching to nominal depth=" << depth << "\n\n";
        }

        template<class Stopwatch, class Transition, class Node>
        void report(int depth, int value, Stopwatch const& stopwatch, Transition transition, Node const& n, Variation const& pv)
        {
                std::cout << "info";

                std::cout << " score ";
                std::cout << std::setw(3) << std::right << print(value);

                std::cout << " depth ";
                std::cout << std::setw(2) << depth;
                std::cout << std::setiosflags(std::ios::fixed) << std::setprecision(1);
                std::cout << "/" << boost::accumulators::mean(statistics_.ply());
                std::cout << std::setprecision(0);
                std::cout << "/" << boost::accumulators::max(statistics_.ply());

                auto const node_count = boost::accumulators::count(statistics_.nodes());
                std::cout << " nodes ";
                constexpr auto node_count_width = 11;
                std::cout << std::setw(node_count_width) << std::right << node_count;

                auto const split = stopwatch.split_time();
                std::cout << " time ";
                constexpr auto time_width = 6;
                std::cout << std::setw(time_width) << split.count();

                auto const nps = static_cast<double>(node_count) / static_cast<double>(std::chrono::duration_cast<std::chrono::seconds>(split).count());
                std::cout << " nps ";
                std::cout << std::dec << std::setiosflags(std::ios::fixed) << std::setprecision(0);
                constexpr auto nps_width = 7;
                std::cout << std::setw(nps_width) << nps;

                auto const hashfull = 1000 * (static_cast<double>(TT.size()) / static_cast<double>(TT.capacity()));
                std::cout << " hashfull ";
                std::cout << std::setw(4) << std::right << hashfull;

                std::cout << '\n';
                print_pv(transition, n, pv);
        }

        template<class Transition, class Node>
        void insert_pv(Transition transition, Node const& n, Variation const& pv, int value, int ply = 0)
        {
                auto const depth = static_cast<int>(pv.size()) - ply;
                if (depth == 0) {
                        assert(
                                (value == eval::score(n.state())) or
                                (value == draw_value() and is_draw(n.state())) or
                                (value == loss_min() and transition.empty(n.state()))
                                // NOTE: with endgame databases, delayed losses can occur at the tips of the pv
                        );
                        TT.insert(n, Transposition(value, Bound::exact, depth, Transposition::no_move()));
                        return;
                }

                auto const moves     = transition.generate(n.state());
                auto const index     = static_cast<std::size_t>(pv[static_cast<std::size_t>(ply)]) % moves.size();
                auto const best_move = moves[index];
                TT.insert(n, Transposition(value, Bound::exact, depth, static_cast<int>(index)));

                insert_pv(transition, child(n, best_move), pv, -stretch(value), ply + 1);
        }

        template<class Transition, class Node>
        void print_pv(Transition transition, Node const& n, Variation const& pv, int ply = 0)
        {
                auto const depth = static_cast<int>(pv.size()) - ply;
                if (depth == 0) {
                        std::cout << '\n' /*'\n'*/;
                        std::cout << diag << n.state();
                        return;
                }

                auto const moves     = transition.generate(n.state());
                auto const best_move = moves[static_cast<std::size_t>(pv[static_cast<std::size_t>(ply)]) % moves.size()];

                if (not(ply % 2)) {
                        std::cout << std::setw(2) << std::right << ((ply / 2) + 1) << ". ";
                }
                std::cout << best_move;
                constexpr auto plies_per_line = 10;
                std::cout << ((ply % plies_per_line == plies_per_line - 1) ? '\n' : ' ');

                auto q = child(n, best_move);
                // if (q.same_king_move(!q.to_move()))
                // std::cout << "^" << q.same_king_move(!q.to_move());
                print_pv(transition, q, pv, ply + 1);
        }

        [[nodiscard]] auto is_pv(int node) const -> bool
        {
                return node == PV;
        }

        // implementation
        static const auto ROOT_ID_INCREMENT = 2;

        // 8-byte hash entries: 32-bit hash signature, 4-byte {value, type, depth, move} content
        // 8-way buckets on 64-byte cache lines, (1 Gb = 2^27 entries)
        // depth-preferred replacement, incremental Zobrist hashing, 64-bit indices
        using TranspositionTable = hash::set_associative_cache<
                node_type,
                Transposition,
                4,
                hash::EmptyOldMin<hash::Shallowest>,
                extract::UpperBits,
                extract::Hash>;

        TranspositionTable TT;

        // representation
        Statistics statistics_;
        bool interrupted_{false};
};

} // namespace dctl::algo::search

#endif // DCTL_ALGO_SEARCH_ROOT_HPP
