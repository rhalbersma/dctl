//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_EGDB_DIVIDE_HPP
#define DCTL_EGDB_DIVIDE_HPP

#include <dctl/egdb/detail/index.hpp>
#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/topological_sort.hpp>
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <numeric>
#include <utility> // pair
#include <vector>  // vector

namespace dctl::egdb {

template<class Position>
class dependencies
{
        using subdivision_type = subdivision<Position>;
        std::vector<subdivision_type> m_subdivisions;
        using Graph = boost::adjacency_list<>;
        Graph m_graph;
        using edge_type  = std::pair<std::size_t, std::size_t>;
        using vertex_map = boost::property_map<Graph, boost::vertex_index_t>::type;
        vertex_map m_vertex_map;

public:
        explicit dependencies(std::size_t n)
        {
                for (auto in = 2UZ; in <= n; ++in) {
                        subdivide(in);
                }
                create_graph();
        }

        dependencies(std::size_t b, std::size_t w)
        {
                auto const n = b + w;
                for (auto in = 2UZ; in <= n; ++in) {
                        for (auto ib = in - std::min(in - 1, w); ib <= std::min(b, in - 1); ++ib) {
                                auto const iw = in - ib;
                                assert(in - std::min(in - 1, b) <= iw);
                                assert(iw <= std::min(w, in - 1));
                                subdivide(ib, iw);
                        }
                }
                create_graph();
        }

        dependencies(std::size_t b, std::size_t w, std::size_t bp, std::size_t wp)
        {
                assert(bp <= b);
                assert(wp <= w);
                auto const n = b + w;
                for (auto in = 2UZ; in <= n; ++in) {
                        for (auto ib = in - std::min(in - 1, w); ib <= std::min(b, in - 1); ++ib) {
                                auto const iw = in - ib;
                                assert(in - std::min(in - 1, b) <= iw);
                                assert(iw <= std::min(w, in - 1));
                                for (auto ibp = 0UZ; ibp <= std::min(bp, ib); ++ibp) {
                                        for (auto iwp = 0UZ; iwp <= std::min(wp, iw); ++iwp) {
                                                subdivide(ib, iw, ibp, iwp);
                                        }
                                }
                        }
                }
                create_graph();
        }

        auto print_vertices() const
        {
                std::cout << "---------\n";

                std::cout << "vertices(g) = " << boost::num_vertices(m_graph) << " = ";
                for (auto vp = vertices(m_graph); vp.first != vp.second; ++vp.first) {
                        std::cout << m_vertex_map[*vp.first] << " ";
                }
                std::cout << "\n";
        }

        auto print_edges() const
        {
                std::cout << "---------\n";

                std::cout << "edges(g) = " << boost::num_edges(m_graph) << " = ";
                boost::graph_traits<Graph>::edge_iterator ei;
                boost::graph_traits<Graph>::edge_iterator ei_end;
                for (boost::tie(ei, ei_end) = boost::edges(m_graph); ei != ei_end; ++ei) {
                        std::cout << "(" << m_vertex_map[boost::source(*ei, m_graph)]
                                  << "," << m_vertex_map[boost::target(*ei, m_graph)] << ") ";
                }
                std::cout << "\n";
        }

        auto sort()
        {
                std::vector<unsigned> ordered;
                boost::topological_sort(m_graph, std::back_inserter(ordered));
                std::cout << "Topologically sorted = ";
                std::cout << std::boolalpha << std::ranges::is_sorted(ordered) << "\n";
        }

private:
        void subdivide(std::size_t n)
        {
                assert(2 <= n);
                for (auto b = 1UZ; b < n; ++b) {
                        auto const w = n - b;
                        assert(1 <= w);
                        assert(w < n);
                        subdivide(b, w);
                }
        }

        void subdivide(std::size_t b, std::size_t w)
        {
                assert(1 <= b);
                assert(1 <= w);
                for (auto bp = 0UZ; bp <= b; ++bp) {
                        for (auto wp = 0UZ; wp <= w; ++wp) {
                                subdivide(b, w, bp, wp);
                        }
                }
        }

        void subdivide(std::size_t b, std::size_t w, std::size_t bp, std::size_t wp)
        {
                assert(bp <= b);
                assert(wp <= w);
                m_subdivisions.emplace_back(b, w, bp, wp);
                auto const& s            = m_subdivisions.back();
                constexpr auto gib_scale = static_cast<double>(1ULL << 32);
                std::cout << "Adding: " << s.to_string() << ", ";
                std::cout << "size = " << static_cast<double>(s.size()) / gib_scale << " GiB, ";
                std::cout << "legal = " << s.legal() << "\n";
        }

        void create_graph()
        {
                auto const sum = std::accumulate(m_subdivisions.begin(), m_subdivisions.end(), 0UZ, [](auto res, auto const& s) {
                        return res + s.size();
                });

                auto const leg = std::accumulate(m_subdivisions.begin(), m_subdivisions.end(), 0UZ, [](auto res, auto const& s) {
                        return res + s.legal();
                });

                auto const max = (*std::max_element(m_subdivisions.begin(), m_subdivisions.end(), [](auto const& lhs, auto const& rhs) {
                                         return lhs.size() < rhs.size();
                                 })).size();

                std::ranges::sort(m_subdivisions, [](auto const& lhs, auto const& rhs) {
                        return lhs.size() < rhs.size();
                });

                for (auto const& s : m_subdivisions) {
                        std::cout << s.to_string() << ", size = ";
                        std::cout << s.size() << ", ";
                        std::cout << "legal = " << s.legal() << ", ";
                        std::cout << "overhead = " << static_cast<double>(s.size()) / static_cast<double>(s.legal()) << "\n";
                }

                std::cout << "Total files = " << m_subdivisions.size() << "\n";
                std::cout << "Total size = " << sum << "\n";
                std::cout << "Total positions = " << leg << "\n";
                constexpr auto gib_scale = static_cast<double>(1ULL << 32);
                std::cout << "Max size = " << static_cast<double>(max) / gib_scale << " GiB\n";
                /*
                                for (auto i = 0u; i < m_subdivisions.size(); ++i) {
                                        for (auto j = i + 1; j < m_subdivisions.size(); ++j) {
                                                if (depends_on{}(m_subdivisions[j], m_subdivisions[i])) {
                                                        boost::add_edge(j, i, m_graph);
                                                }
                                                assert(not depends_on{}(m_subdivisions[i], m_subdivisions[j]));
                                        }
                                }
                                m_vertex_map = boost::get(boost::vertex_index, m_graph);*/
        }
};

} // namespace dctl::egdb

#endif // DCTL_EGDB_DIVIDE_HPP
