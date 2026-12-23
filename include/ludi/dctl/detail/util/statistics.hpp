//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_UTIL_STATISTICS_HPP
#define LUDI_DCTL_DETAIL_UTIL_STATISTICS_HPP

#include <boost/accumulators/accumulators.hpp>
#include <boost/accumulators/statistics/count.hpp>
#include <boost/accumulators/statistics/max.hpp>
#include <boost/accumulators/statistics/mean.hpp>
#include <boost/accumulators/statistics/stats.hpp>
#include <cstddef> // size_t

namespace ludi::dctl {

class Statistics
{
public:
        using NodeStats = boost::accumulators::accumulator_set<std::size_t, boost::accumulators::stats<boost::accumulators::tag::count>>;
        using PlyStats  = boost::accumulators::accumulator_set<double, boost::accumulators::stats<boost::accumulators::tag::mean, boost::accumulators::tag::max>>;

        // modifiers

        void reset()
        {
                nodes_ = NodeStats();
                ply_   = PlyStats();
        }

        void collect(int ply)
        {
                nodes_(1);
                ply_(ply);
        }

        // observers

        [[nodiscard]] auto nodes() const -> NodeStats
        {
                return nodes_;
        }

        [[nodiscard]] auto ply() const -> PlyStats
        {
                return ply_;
        }

private:
        // representation

        NodeStats nodes_;
        PlyStats ply_;
};

} // namespace ludi::dctl

#endif // LUDI_DCTL_DETAIL_UTIL_STATISTICS_HPP
