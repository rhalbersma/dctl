//          Copyright Rein Halbersma 2010-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DCTL_DETAIL_UI_HUB_ENGINE_HPP
#define LUDI_DCTL_DETAIL_UI_HUB_ENGINE_HPP

#include <ludi/dctl/detail/search/objective.hpp> // goal, search_objective
#include <ludi/dctl/detail/search/table.hpp>     // cache, entries_per_set
#include <ludi/dctl/detail/ui/hub/limits.hpp>    // limits, read_limits, read_number
#include <ludi/dctl/detail/ui/hub/line.hpp>      // line, quoted
#include <ludi/dctl/detail/ui/hub/player.hpp>    // player
#include <ludi/dctl/detail/util/units.hpp>
#include <ludi/dctl/detail/variant.hpp> // frisian, international, killer
#include <algorithm>                    // clamp
#include <bit>                          // bit_floor
#include <chrono>                       // steady_clock
#include <concepts>                     // same_as
#include <cstddef>                      // size_t
#include <cstdint>                      // uint64_t
#include <format>                       // format
#include <optional>                     // optional
#include <string>                       // string
#include <string_view>                  // string_view
#include <type_traits>                  // remove_cvref_t
#include <variant>                      // monostate, variant, visit

namespace ludi::dctl::hub {

// Where the lines to and from the other side go: receive waits for the next line, and returns none once there will be no
// more; poll returns a line only if there is one already, and is_closed tells whether there will be another.
template<class T>
concept channel = requires (T& t, std::string_view text) {
        { t.receive() } -> std::same_as<std::optional<std::string>>;
        { t.poll() } -> std::same_as<std::optional<std::string>>;
        { t.is_closed() } -> std::same_as<bool>;
        t.send(text);
};

// An engine that a graphical interface plays draughts with, over version 2 of the Hub protocol. It runs in one thread: a
// search looks at the channel itself every few nodes.
// https://github.com/rhalbersma/hub/blob/master/protocol.txt
template<channel Channel>
class engine
{
        using clock = std::chrono::steady_clock;

        // The size of the hash table, in MiB.
        static constexpr auto min_hash     = std::uint64_t{1};
        static constexpr auto default_hash = std::uint64_t{64};
        static constexpr auto max_hash     = std::uint64_t{sizeof(std::size_t) > 4 ? 65'536 : 1'024};

        using normal       = player<variants::international>;
        using killer       = player<variants::killer>;
        using breakthrough = player<variants::international, search_objective{.goal = goal::kingscourt}>;
        using frisian      = player<variants::frisian>;
        using losing       = player<variants::international, search_objective{.is_misere = true}>;

        Channel* m_channel;
        std::string m_variant = "normal";
        std::uint64_t m_hash  = default_hash;
        std::variant<std::monostate, normal, killer, breakthrough, frisian, losing> m_player;
        limits m_limits;
        bool m_is_ready = false; // whether there is a state to search
        bool m_has_quit = false;

        void send_error(std::string_view message)
        {
                m_channel->send(std::format("error message={}", quoted(message)));
        }

        void introduce()
        {
                m_channel->send(R"(id name=Ludi version=0.1.0 author="Rein Halbersma" country=Netherlands)");
                m_channel->send(std::format(R"(param name=variant value={} type=enum values="normal killer bt frisian losing")", m_variant));
                m_channel->send(std::format("param name=hash value={} type=int min={} max={}", m_hash, min_hash, max_hash));
                m_channel->send("wait");
        }

        void set_parameter(line const& l)
        {
                auto const name  = l.find("name").value_or("");
                auto const value = l.find("value").value_or("");
                if (name == "variant") {
                        m_variant = value;
                } else if (name == "hash") {
                        if (auto const n = read_number<std::uint64_t>(value); n) {
                                m_hash = std::clamp(*n, min_hash, max_hash);
                        } else {
                                send_error(std::format("hash is not {}", value));
                        }
                }
        }

        void initialize()
        {
                constexpr auto bytes_per_set = detail::search::entries_per_set * sizeof(detail::search::cache::value_type);
                auto const hash_size         = static_cast<std::size_t>(std::bit_floor(m_hash * 1_MiB / bytes_per_set));

                m_is_ready = false;
                m_player   = std::monostate();
                if (m_variant == "normal") {
                        m_player.template emplace<normal>(hash_size);
                } else if (m_variant == "killer") {
                        m_player.template emplace<killer>(hash_size);
                } else if (m_variant == "bt") {
                        m_player.template emplace<breakthrough>(hash_size);
                } else if (m_variant == "frisian") {
                        m_player.template emplace<frisian>(hash_size);
                } else if (m_variant == "losing") {
                        m_player.template emplace<losing>(hash_size);
                } else {
                        send_error(std::format("there is no variant {}", m_variant));
                        return;
                }
                m_channel->send("ready");
        }

        // Calls a function with the player of the chosen variant.
        void with_player(auto fun)
        {
                std::visit(
                        [&](auto& p) -> void {
                                if constexpr (std::same_as<std::remove_cvref_t<decltype(p)>, std::monostate>) {
                                        send_error("init comes first");
                                } else {
                                        fun(p);
                                }
                        },
                        m_player
                );
        }

        void set_state(line const& l)
        {
                with_player([&](auto& p) -> void {
                        auto const error = p.set_state(l.find("pos").value_or(""), l.find("moves").value_or(""));
                        m_is_ready       = not error;
                        if (error) {
                                send_error(*error);
                        }
                });
        }

        void set_limits(line const& l)
        {
                if (auto const found = read_limits(l); found) {
                        m_limits = *found;
                } else {
                        send_error("the level has a number that is not one");
                }
        }

        void go(line const& l)
        {
                with_player([&](auto& p) -> void {
                        if (not m_is_ready) {
                                send_error("there is no position to search");
                                return;
                        }
                        auto start        = clock::now();
                        auto is_pondering = l.contains("ponder");
                        auto is_stopped   = false;
                        auto const hear   = [&](std::string const& text) -> void {
                                auto const command = line(text).command();
                                if (command == "ping") {
                                        m_channel->send("pong");
                                } else if (command == "stop") {
                                        is_stopped = true;
                                } else if (command == "ponder-hit") {
                                        is_pondering = false;
                                        start        = clock::now(); // of the engine's own time
                                } else if (command == "quit") {
                                        m_has_quit = true;
                                }
                        };
                        auto const stop = [&](std::size_t nodes) -> bool {
                                while (auto const text = m_channel->poll()) {
                                        hear(*text);
                                }
                                m_has_quit = m_has_quit or m_channel->is_closed();
                                return is_stopped or m_has_quit or
                                       (not is_pondering and (nodes >= m_limits.nodes or clock::now() - start >= m_limits.time));
                        };
                        m_channel->send(p.go(m_limits, l.contains("think"), stop, [&](std::string_view text) -> void { m_channel->send(text); }));
                });
        }

        void obey(line const& l)
        {
                auto const command = l.command();
                if (command == "hub") {
                        introduce();
                } else if (command == "set-param") {
                        set_parameter(l);
                } else if (command == "init") {
                        initialize();
                } else if (command == "pos") {
                        set_state(l);
                } else if (command == "level") {
                        set_limits(l);
                } else if (command == "go") {
                        go(l);
                } else if (command == "new-game") {
                        with_player([](auto& p) -> void { p.new_game(); });
                } else if (command == "ping") {
                        m_channel->send("pong");
                } else if (command == "quit") {
                        m_has_quit = true;
                }
                // The protocol has both sides ignore what they do not know, so that it can grow.
        }

public:
        [[nodiscard]] explicit engine(Channel* c) noexcept
                : m_channel(c)
        {}

        // Does what it is told, until it is told to quit or the channel closes.
        void run()
        {
                while (not m_has_quit) {
                        auto const text = m_channel->receive();
                        if (not text) {
                                break;
                        }
                        obey(line(*text));
                }
        }
};

} // namespace ludi::dctl::hub

#endif // LUDI_DCTL_DETAIL_UI_HUB_ENGINE_HPP
