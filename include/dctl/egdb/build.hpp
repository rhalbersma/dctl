//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_EGDB_BUILD_HPP
#define DCTL_EGDB_BUILD_HPP

#include <dctl/core/state/color.hpp> // black_c, color, white_c
#include <dctl/core/state/piece.hpp> // king_c, pawn_c
#include <dctl/egdb/index.hpp>       // subdivision
#include <dctl/util/type_traits.hpp> // board_t, position_t
#include <array>                     // array
#include <chrono>                    // duration, system_clock
#include <cstddef>                   // size_t
#include <iostream>                  // cout
#include <ratio>                     // micro
#include <vector>                    // vector

namespace dctl::egdb {

template<class State, class Successor>
class build
{
        using position_type = core::position_t<State>;
        using subdb_type    = subdivision<position_type>;
        subdb_type m_subdb;

        std::vector<int> btm_dtm, wtm_dtm;
        std::array<std::size_t, 3> btm_wld{};
        std::array<std::size_t, 3> wtm_wld{};
        std::size_t num_illegal{};
        std::size_t num_legal{};

        static constexpr auto illegal = -2;
        static constexpr auto unknown = -1;
        static constexpr auto win     = 0;
        static constexpr auto loss    = 1;
        static constexpr auto draw    = 2;

public:
        explicit build(subdb_type const& subdb)
                : m_subdb{subdb}
                , btm_dtm(size(), unknown)
                , wtm_dtm(size(), unknown)
        {}

        auto init()
        {
                std::cout << "Initializing illegal positions and immediate losses.\n";
                using namespace std::chrono;
                auto const t0 = system_clock::now();

                for (std::size_t index = 0; index < size(); ++index) {
                        auto const p = unrank_position(index);
                        if (not p) {
                                btm_dtm[index] = illegal;
                                wtm_dtm[index] = illegal;
                                ++num_illegal;
                                continue;
                        }
                        num_legal += (rank_position(p.value()) == index);

                        if (not Successor{}.detect(State{p.value(), core::color::black})) {
                                btm_dtm[index] = 0;
                                ++btm_wld[loss];
                        }
                        if (not Successor{}.detect(State{p.value(), core::color::white})) {
                                wtm_dtm[index] = 0;
                                ++wtm_wld[loss];
                        }
                }

                auto const dt = system_clock::now() - t0;
                auto const s  = duration<double>(dt);
                auto const us = duration<double, std::micro>(dt);
                std::cout << "Size = " << size() << " nodes, ";
                std::cout << s.count() << "s, ";
                std::cout << size() / us.count() << "Mnps" << "\n";
                print_wld();
        }

        auto conversion()
        {
                std::cout << "Forward pass.\n";
                using namespace std::chrono;
                auto const t0 = std::chrono::system_clock::now();

                auto num_pos = 0UZ;
                for (std::size_t index = 0; index < size(); ++index) {
                        if (btm_dtm[index] == illegal) {
                                continue;
                        }
                        auto const p = unrank_position(index);
                        num_pos += (rank_position(p.value()) == index);
                }

                auto const dt = system_clock::now() - t0;
                auto const s  = duration<double>(dt);
                auto const us = duration<double, std::micro>(dt);
                std::cout << "Size = " << size() << " nodes, ";
                std::cout << s.count() << "s, ";
                std::cout << size() / us.count() << "Mnps" << "\n";
                print_wld();
        }

        auto size() const noexcept
        {
                return m_subdb.size();
        }

        auto rank_position(position_type const& p) const
        {
                return m_subdb.rank_position(p);
        }

        auto unrank_position(std::size_t index) const
        {
                return m_subdb.unrank_position(index);
        }

        // for debugging

        template<class IntSet>
        auto prbit_set(IntSet const& is) const
        {
                std::cout << " { ";
                for (auto const sq : is) {
                        std::cout << (core::board_t<State>::numeric0(sq)) << ", ";
                }
                std::cout << " } ";
        }

        template<class Position>
        auto print_pos(Position const& p) const
        {
                print_set(p.pieces(core::black_c, core::pawn_c));
                print_set(p.pieces(core::white_c, core::pawn_c));
                print_set(p.pieces(core::black_c, core::king_c));
                print_set(p.pieces(core::white_c, core::king_c));
        }

        auto print_wld() const
        {
                std::cout << "btm WLD count: ";
                std::cout << "W = " << btm_wld[win] << ", ";
                std::cout << "L = " << btm_wld[loss] << ", ";
                std::cout << "D = " << btm_wld[draw] << "\n";
                std::cout << "wtm WLD count: ";
                std::cout << "W = " << wtm_wld[win] << ", ";
                std::cout << "L = " << wtm_wld[loss] << ", ";
                std::cout << "D = " << wtm_wld[draw] << "\n";
        }
};

} // namespace dctl::egdb

#endif // DCTL_EGDB_BUILD_HPP
