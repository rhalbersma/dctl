//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dctl/ui/hub.hpp> // engine
#include <condition_variable>   // condition_variable
#include <cstdio>               // fflush, stdout
#include <iostream>             // cin
#include <mutex>                // mutex, scoped_lock, unique_lock
#include <optional>             // nullopt, optional
#include <print>                // println
#include <queue>                // queue
#include <string>               // getline, string
#include <string_view>          // string_view
#include <thread>               // thread
#include <utility>              // move

namespace {

// The standard input and output. A thread of its own reads ahead, so that a search can look for a line without waiting.
class console
{
        std::mutex m_mutex;
        std::condition_variable m_has_news;
        std::queue<std::string> m_lines;
        bool m_is_at_end = false;
        std::thread m_reader;

        void read()
        {
                // The last line is quit, after which nobody would end a wait for more.
                for (std::string text; not text.starts_with("quit") and std::getline(std::cin, text);) {
                        auto const lock = std::scoped_lock(m_mutex);
                        m_lines.push(text);
                        m_has_news.notify_one();
                }
                auto const lock = std::scoped_lock(m_mutex);
                m_is_at_end     = true;
                m_has_news.notify_one();
        }

        [[nodiscard]] auto pop()
                -> std::optional<std::string>
        {
                if (m_lines.empty()) {
                        return std::nullopt;
                }
                auto text = std::move(m_lines.front());
                m_lines.pop();
                return text;
        }

public:
        console()
                : m_reader([this] -> void { read(); })
        {}

        console(console const&)                    = delete;
        auto operator=(console const&) -> console& = delete;

        ~console()
        {
                m_reader.join();
        }

        [[nodiscard]] auto receive()
                -> std::optional<std::string>
        {
                auto lock = std::unique_lock(m_mutex);
                m_has_news.wait(lock, [this] -> bool { return m_is_at_end or not m_lines.empty(); });
                return pop();
        }

        [[nodiscard]] auto poll()
                -> std::optional<std::string>
        {
                auto const lock = std::scoped_lock(m_mutex);
                return pop();
        }

        [[nodiscard]] auto is_closed()
                -> bool
        {
                auto const lock = std::scoped_lock(m_mutex);
                return m_is_at_end and m_lines.empty();
        }

        static void send(std::string_view text)
        {
                std::println("{}", text);
                std::fflush(stdout);
        }
};

} // namespace

// An engine for a graphical interface such as Hub, which starts this program and talks to it over a pipe.
// NOLINTNEXTLINE(bugprone-exception-escape): an error may end the program
auto main() -> int
{
        auto c = console();
        ludi::dctl::hub::engine(&c).run();
}
