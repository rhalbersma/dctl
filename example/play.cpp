//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl.hpp>
#include <algorithm>
#include <cctype>
#include <charconv>
#include <cstddef>
#include <cstdio>
#include <format>
#include <iostream>
#include <print>
#include <stack>
#include <string>
#include <system_error>

using namespace ludi::dctl;

auto main() -> int
{
        using State = basic_state<variants::international>;

        auto initial = pdn::read<variants::international>{}("B:BK17,K24:W6,9,10,11,20,21,22,23,30,K31,33,37,41,42,43,44,46");

        std::stack<State> game;
        game.push(initial);

        while (true) {
                auto const state = game.top();
                std::println("{0:d}{0:f}", state);

                auto actions = ludi::dctl::basic_successor<variants::international>::actions(state);
                std::ranges::sort(actions, [](auto const& lhs, auto const& rhs) {
                        return std::format("{:n}", lhs) < std::format("{:n}", rhs);
                });

                if (actions.empty()) {
                        std::print("\nNo valid moves (Undo or stop [u/s]): ");
                } else {
                        auto index = 0;
                        for (auto const& a : actions) {
                                std::println("{:2}. {}", index++, a);
                        }
                        std::print("\nEnter move number, undo or stop [0/u/s]): ");
                }

                int choice = 0;

                std::fflush(stdout); // the prompt has no newline
                for (std::string input; std::getline(std::cin, input);) {
                        std::ranges::transform(input, input.begin(), ::tolower);

                        if (actions.empty()) {
                                if (input.empty() or input == "u") {
                                        choice = -2;
                                } else if (input == "s") {
                                        choice = -1;
                                } else {
                                        std::println("Invalid input");
                                        continue;
                                }
                        } else {
                                if (std::from_chars(input.data(), input.data() + input.size(), choice).ec != std::errc()) {
                                        if (input.empty()) {
                                                choice = 0;
                                        } else if (input == "s") {
                                                choice = -1;
                                        } else if (input == "u") {
                                                choice = -2;
                                        } else {
                                                std::println("Invalid input");
                                                continue;
                                        }
                                } else if (choice < 0 or static_cast<std::size_t>(choice) >= actions.size()) {
                                        std::println("Invalid input");
                                        continue;
                                }
                        }
                        break;
                }

                if (choice == -1) {
                        break;
                }
                if (choice == -2) {
                        if (game.size() > 1) {
                                game.pop();
                        } else {
                                std::println("Cannot undo from the initial position!");
                        }
                        continue;
                }

                auto const a = actions[static_cast<std::size_t>(choice)];
                game.push(basic_successor<variants::international>::result(state, a));
        }
}
