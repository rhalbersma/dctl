//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_UTIL_STOPWATCH_HPP
#define LUDI_DCTL_DETAIL_UTIL_STOPWATCH_HPP

#include <cassert> // assert
#include <chrono>  // duration_cast, steady_clock, milliseconds
#include <vector>  // vector

namespace ludi::dctl::util {

class Stopwatch
{
        using units = std::chrono::milliseconds;
        using clock = std::chrono::steady_clock;

        std::vector<clock::time_point> splits;
        bool is_running = false;

        [[nodiscard]] auto invariant() const noexcept -> bool
        {
                return (not splits.empty() or not is_running) and
                       (splits.size() != 1 or is_running);
        }

public:
        Stopwatch() noexcept
        {
                assert(invariant());
        }

        void start_stop()
        {
                if (not is_running) {
                        start();
                } else {
                        stop();
                }
                assert(invariant());
        }

        void split_reset()
        {
                if (is_running) {
                        split();
                } else {
                        reset();
                }
                assert(invariant());
        }

        [[nodiscard]] auto elapsed_time() const noexcept -> units
        {
                using namespace std::chrono;
                return is_running ? duration_cast<units>(clock::now() - splits.front()) : split_time();
        }

        [[nodiscard]] auto split_time() const noexcept -> units
        {
                using namespace std::chrono;
                auto const N = splits.size();
                switch (N) {
                        case 0:
                                return units::zero();
                        case 1:
                                return duration_cast<units>(clock::now() - splits.front());
                        default:
                                return duration_cast<units>(splits.back() - splits.front());
                }
        }

        [[nodiscard]] auto lap_time() const noexcept -> units
        {
                using namespace std::chrono;
                auto const N = splits.size();
                switch (N) {
                        case 0:
                                return units::zero();
                        case 1:
                                return duration_cast<units>(clock::now() - splits[N - 1]);
                        default:
                                return duration_cast<units>(splits[N - 1] - splits[N - 2]);
                }
        }

private:
        void start()
        {
                assert(not is_running);
                is_running = true;
                split();
        }

        void stop()
        {
                assert(is_running);
                split();
                is_running = false;
        }

        void split()
        {
                assert(is_running);
                splits.push_back(clock::now());
        }

        void reset()
        {
                assert(not is_running);
                splits.clear();
        }
};

} // namespace ludi::dctl::util

#endif // LUDI_DCTL_DETAIL_UTIL_STOPWATCH_HPP
