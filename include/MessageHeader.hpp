//
// Created by Logan Kline on 11/5/26.
//

#ifndef TELEMETRY_COMMAND_SYSTEM_MESSAGEHEADER_HPP
#define TELEMETRY_COMMAND_SYSTEM_MESSAGEHEADER_HPP
#include <cstdint>

enum class MessageType : std::uint32_t {
    TELEMETRY = 1,
    COMMAND = 2,
    ACK = 3,
};

struct MessageHeader {
    MessageType type;
    std::uint32_t payloadLength;
};

#endif //TELEMETRY_COMMAND_SYSTEM_MESSAGEHEADER_HPP
