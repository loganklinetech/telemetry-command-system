//
// Created by Logan Kline on 10/28/26.
//

#ifndef TELEMETRY_COMMAND_SYSTEM_COMMAND_HPP
#define TELEMETRY_COMMAND_SYSTEM_COMMAND_HPP
#include <cstdint>

enum class CommandType {
    START,
    STOP,
    RESET
};

struct Command {
    std::uint32_t sequence_number;
    CommandType type;
};

#endif //TELEMETRY_COMMAND_SYSTEM_COMMAND_HPP
