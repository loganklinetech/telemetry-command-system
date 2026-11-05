//
// Created by Logan Kline on 11/5/26.
//

#ifndef TELEMETRY_COMMAND_SYSTEM_MESSAGEHEADERSERIALIZER_HPP
#define TELEMETRY_COMMAND_SYSTEM_MESSAGEHEADERSERIALIZER_HPP
#include <array>
#include <cstdint>

#include "MessageHeader.hpp"


class MessageHeaderSerializer {
    public:
        static std::array<std::uint8_t, 8> Serialize(const MessageHeader& header);
        static MessageHeader Deserialize(const std::array<uint8_t, 8>& header);
};



#endif //TELEMETRY_COMMAND_SYSTEM_MESSAGEHEADERSERIALIZER_HPP
