//          Copyright Rein Halbersma 2010-2023.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef DCTL_CORE_UI_DXP_MESSAGE_HPP
#define DCTL_CORE_UI_DXP_MESSAGE_HPP

#include <chrono>       // minutes, seconds
#include <cstddef>      // size_t
#include <functional>   // function
#include <iomanip>      // setfill, setw
#include <map>          // map
#include <sstream>      // stringstream
#include <stdexcept>    // invalid_argument
#include <string>       // stoi, string
#include <utility>      // move
#include <variant>      // variant
#include <vector>       // vector



namespace dctl::core::dxp::inline v1 {

// The Layer 2 protocol description can be found at:
// http://www.mesander.nl/damexchange/edxplg2.htm

inline constexpr auto name_length = 32UZ;

class gamereq
{
        // The format and semantics of the GAMEREQ message type can be found at:
        // http://www.mesander.nl/damexchange/egamereq.htm

        static constexpr auto s_header = "R";
        static constexpr auto s_version = 1;
        static constexpr auto s_color_to_move_first = 'W';
        static constexpr auto s_starting_position = "\
                  z   z   z   z   z \
                z   z   z   z   z   \
                  z   z   z   z   z \
                z   z   z   z   z   \
                  e   e   e   e   e \
                e   e   e   e   e   \
                  w   w   w   w   w \
                w   w   w   w   w   \
                  w   w   w   w   w \
                w   w   w   w   w   \
        ";
        int m_version;
        std::string m_initiator_name;
        char m_follower_color;
        std::chrono::minutes m_thinking_time;
        int m_number_of_moves;
        char m_starting_position;
        char m_color_to_move_first;
        std::string m_position;

        static constexpr auto version_length       = 2UZ;
        static constexpr auto name_offset          = version_length;
        static constexpr auto color_offset         = name_offset + name_length;
        static constexpr auto time_offset          = color_offset + 1;
        static constexpr auto count_length         = 3UZ;
        static constexpr auto moves_offset         = time_offset + count_length;
        static constexpr auto start_offset         = moves_offset + count_length;
        static constexpr auto first_color_offset   = start_offset + 1;
        static constexpr auto position_offset      = first_color_offset + 1;
        static constexpr auto position_length      = 50UZ;
public:
        explicit gamereq(std::string const& message)
        :
                m_version{std::stoi(message.substr(0, version_length))},
                m_initiator_name{message.substr(name_offset, name_length)},
                m_follower_color{message[color_offset]},
                m_thinking_time{std::stoi(message.substr(time_offset, count_length))},
                m_number_of_moves{std::stoi(message.substr(moves_offset, count_length))},
                m_starting_position{message[start_offset]}
        {
                if (m_starting_position == 'A') {
                        m_color_to_move_first = s_color_to_move_first;
                        m_position = s_starting_position;
                } else if (m_starting_position == 'B') {
                        m_color_to_move_first = message[first_color_offset];
                        m_position = message.substr(position_offset, position_length);
                }
        }

        gamereq(std::string in, char const fc, std::chrono::minutes const tt, int const nofm)
        :
                m_version{s_version},
                m_initiator_name{std::move(in)},
                m_follower_color{fc},
                m_thinking_time{tt},
                m_number_of_moves{nofm},
                m_starting_position{'A'},
                m_color_to_move_first{s_color_to_move_first},
                m_position{s_starting_position}
        {}

        gamereq(std::string in, char const fc, std::chrono::minutes const tt, int const nofm, char const ctmf, std::string p)
        :
                m_version{s_version},
                m_initiator_name{std::move(in)},
                m_follower_color{fc},
                m_thinking_time{tt},
                m_number_of_moves{nofm},
                m_starting_position{'B'},
                m_color_to_move_first{ctmf},
                m_position{std::move(p)}
        {}

        static constexpr auto header() noexcept
        {
                return s_header;
        }

        [[nodiscard]] auto version() const
        {
                return m_version;
        }

        [[nodiscard]] auto initiator_name() const
        {
                return m_initiator_name;
        }

        [[nodiscard]] auto follower_color() const
        {
                return m_follower_color;
        }

        [[nodiscard]] auto thinking_time() const
        {
                return m_thinking_time;
        }

        [[nodiscard]] auto number_of_moves() const
        {
                return m_number_of_moves;
        }

        [[nodiscard]] auto starting_position() const
        {
                return m_starting_position;
        }

        [[nodiscard]] auto color_to_move_first() const
        {
                return m_color_to_move_first;
        }

        [[nodiscard]] auto position() const
        {
                return m_position;
        }

        [[nodiscard]] auto str() const
        {
                std::stringstream sstr;
                sstr << header();
                sstr << std::setw(2) << std::setfill('0') << version();
                sstr << initiator_name();
                sstr << follower_color();
                sstr << std::setw(3) << thinking_time().count();
                sstr << std::setw(3) << number_of_moves();
                sstr << starting_position();
                if (starting_position() == 'B') {
                        sstr << color_to_move_first();
                        sstr << position();
                }
                return sstr.str();
        }
};

class gameacc
{
        // The format and semantics of the GAMEACC message type can be found at:
        // http://www.mesander.nl/damexchange/egameacc.htm

        static constexpr auto s_header = "A";
        std::string m_follower_name;
        int m_acceptance_code;
public:
        explicit gameacc(std::string const& message)
        :
                m_follower_name{message.substr(0, name_length)},
                m_acceptance_code{std::stoi(message.substr(name_length, 1))}
        {}

        gameacc(std::string fn, int const ac)
        :
                m_follower_name{std::move(fn)},
                m_acceptance_code{ac}
        {}

        static constexpr auto header() noexcept
        {
                return s_header;
        }

        [[nodiscard]] auto follower_name() const
        {
                return m_follower_name;
        }

        [[nodiscard]] auto acceptance_code() const noexcept
        {
                return m_acceptance_code;
        }

        [[nodiscard]] auto str() const
        {
                std::stringstream sstr;
                sstr << header();
                sstr << follower_name();
                sstr << std::setw(1) << acceptance_code();
                return sstr.str();
        }
};

class move
{
        // The format and semantics of the MOVE message type can be found at:
        // http://www.mesander.nl/damexchange/emove.htm

        static constexpr auto s_header = "M";
        std::chrono::seconds m_time;
        int m_from_field;
        int m_to_field;
        std::vector<int> m_captured_pieces;

        static constexpr auto time_length     = 4UZ;
        static constexpr auto field_length    = 2UZ;
        static constexpr auto from_offset     = time_length;
        static constexpr auto to_offset       = from_offset + field_length;
        static constexpr auto count_offset    = to_offset + field_length;
        static constexpr auto captured_offset = count_offset + field_length;
public:
        explicit move(std::string const& message)
        :
                m_time{std::stoi(message.substr(0, time_length))},
                m_from_field{std::stoi(message.substr(from_offset, field_length))},
                m_to_field{std::stoi(message.substr(to_offset, field_length))}
        {
                for (auto i = 0, n = std::stoi(message.substr(count_offset, field_length)); i < n; ++i) {
                        auto const index = captured_offset + (field_length * static_cast<std::size_t>(i));
                        m_captured_pieces.push_back(std::stoi(message.substr(index, field_length)));
                }
        }

        move(std::chrono::seconds const t, int const ff, int const tf, std::vector<int> const& cp)
        :
                m_time{t},
                m_from_field{ff},
                m_to_field{tf},
                m_captured_pieces{cp}
        {}

        static constexpr auto header() noexcept
        {
                return s_header;
        }

        [[nodiscard]] auto time() const noexcept
        {
                return m_time;
        }

        [[nodiscard]] auto from_field() const noexcept
        {
                return m_from_field;
        }

        [[nodiscard]] auto to_field() const noexcept
        {
                return m_to_field;
        }

        [[nodiscard]] auto number_captured() const noexcept
        {
                return static_cast<int>(m_captured_pieces.size());
        }

        [[nodiscard]] auto captured_pieces() const
        {
                return m_captured_pieces;
        }

        [[nodiscard]] auto str() const
        {
                std::stringstream sstr;
                sstr << header();
                sstr << std::setw(4) << std::setfill('0') << time().count();
                sstr << std::setw(2) << std::setfill('0') << from_field();
                sstr << std::setw(2) << std::setfill('0') << to_field();
                sstr << std::setw(2) << std::setfill('0') << number_captured();
                for (auto const c : captured_pieces()) {
                        sstr << std::setw(2) << std::setfill('0') << c;
                }
                return sstr.str();
        }
};

class gameend
{
        // The format and semantics of the GAMEEND message type can be found at:
        // http://www.mesander.nl/damexchange/egameend.htm

        static constexpr auto s_header = "E";
        int m_reason;
        int m_stop_code;
public:
        explicit gameend(std::string const& message)
        :
                m_reason{std::stoi(message.substr(0, 1))},
                m_stop_code{std::stoi(message.substr(1, 1))}
        {}

        gameend(int const r, int const sc) noexcept
        :
                m_reason{r},
                m_stop_code{sc}
        {}

        static constexpr auto header() noexcept
        {
                return s_header;
        }

        [[nodiscard]] auto reason() const noexcept
        {
                return m_reason;
        }

        [[nodiscard]] auto stop_code() const noexcept
        {
                return m_stop_code;
        }

        [[nodiscard]] auto str() const
        {
                std::stringstream sstr;
                sstr << header();
                sstr << std::setw(1) << reason();
                sstr << std::setw(1) << stop_code();
                return sstr.str();
        }
};

class chat
{
        // The format and semantics of the CHAT message type can be found at:
        // http://www.mesander.nl/damexchange/echat.htm

        static constexpr auto s_header = "C";
        std::string m_text;
public:
        explicit chat(std::string message)
        :
                m_text{std::move(message)}
        {}

        static constexpr auto header() noexcept
        {
                return s_header;
        }

        [[nodiscard]] auto text() const
        {
                return m_text;
        }

        [[nodiscard]] auto str() const
        {
                std::stringstream sstr;
                sstr << header();
                sstr << text();
                return sstr.str();
        }
};

class backreq
{
        // The format and semantics of the BACKREQ message type can be found at:
        // http://www.mesander.nl/damexchange/ebackreq.htm

        static constexpr auto s_header = "B";
        int m_move_number;
        char m_color_to_move;
public:
        explicit backreq(std::string const& message)
        :
                m_move_number{std::stoi(message.substr(0, 3))},
                m_color_to_move{message[3]}
        {}

        backreq(int const mn, char const ctm) noexcept
        :
                m_move_number{mn},
                m_color_to_move{ctm}
        {}

        static constexpr auto header() noexcept
        {
                return s_header;
        }

        [[nodiscard]] auto move_number() const noexcept
        {
                return m_move_number;
        }

        [[nodiscard]] auto color_to_move() const noexcept
        {
                return m_color_to_move;
        }

        [[nodiscard]] auto str() const
        {
                std::stringstream sstr;
                sstr << header();
                sstr << std::setw(3) << std::setfill('0') << move_number();
                sstr << color_to_move();
                return sstr.str();
        }
};

class backacc
{
        // The format and semantics of the BACKACC message type can be found at:
        // http://www.mesander.nl/damexchange/ebackacc.htm

        static constexpr auto s_header = "K";
        int m_acceptance_code;
public:
        explicit backacc(std::string const& message)
        :
                m_acceptance_code{std::stoi(message.substr(0, 1))}
        {}

        explicit backacc(int const ac) noexcept
        :
                m_acceptance_code{ac}
        {}

        static constexpr auto header() noexcept
        {
                return s_header;
        }

        [[nodiscard]] auto acceptance_code() const noexcept
        {
                return m_acceptance_code;
        }

        [[nodiscard]] auto str() const
        {
                std::stringstream sstr;
                sstr << header();
                sstr << std::setw(1) << acceptance_code();
                return sstr.str();
        }
};

template<class... Ts>
class basic_factory
{
        std::map<std::string, std::function<std::variant<Ts...>(std::string)>> m_registry;
public:
        basic_factory()
        :
                m_registry{{Ts::header(), [](auto const& arg){ return Ts(arg); }}...}
        {}

        auto operator()(std::string const& arg) const
        {
                if (auto const it = m_registry.find(arg.substr(0, 1)); it != m_registry.end()) {
                        return (it->second)(arg.substr(1));
                }                         throw std::invalid_argument(arg);
               
        }
};

using factory = basic_factory<gamereq, gameacc, move, gameend, chat, backreq, backacc>;

}       // inline namespace v1



#endif // DCTL_CORE_UI_DXP_MESSAGE_HPP
