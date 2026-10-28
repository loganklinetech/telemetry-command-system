//
// Created by Logan Kline on 10/28/26.
//

#ifndef TELEMETRY_COMMAND_SYSTEM_COMMANDSERIALIZER_HPP
#define TELEMETRY_COMMAND_SYSTEM_COMMANDSERIALIZER_HPP
#include <array>

#include "Command.hpp"


class CommandSerializer {
    public:
        static std::array<uint8_t, 8> Serialize(const Command& command);
        static Command Deserialize(const std::array<std::uint8_t, 8>& command);
};




#endif //TELEMETRY_COMMAND_SYSTEM_COMMANDSERIALIZER_HPP
