//
// Created by Logan Kline on 10/28/26.
//

#include "CommandSerializer.hpp"
#include <stdexcept>

std::array<std::uint8_t, 8> CommandSerializer::Serialize(const Command& command) {

    std::array<std::uint8_t, 8> bytes {};

    for (int i = 0; i < 4; i++) {
        bytes[i] = command.sequence_number >> (24 - i * 8) & 0xFF;
    }

    auto commandBits = static_cast<std::uint32_t>(command.type);
    for (int i = 0; i < 4; i++) {
        bytes[4 + i] = commandBits >> (24 - i * 8) & 0xFF;
    }

    return bytes;
}

Command CommandSerializer::Deserialize(const std::array<std::uint8_t, 8>& command) {
    Command commandObject{};

    std::uint32_t sequence_number = 0;
    for (int i = 0; i < 4; i++) {
        sequence_number |= static_cast<std::uint32_t>(command[i]) << (24 - i * 8);
    }
    commandObject.sequence_number = sequence_number;

    std::uint32_t type = 0;
    for (int i = 0; i < 4; i++) {
        type |= static_cast<std::uint32_t>(command[4 + i]) << (24 - i * 8);
    }

    if (type > static_cast<std::uint32_t>(CommandType::RESET)) {
        throw std::invalid_argument("Invalid command type");
    }

    commandObject.type = static_cast<CommandType>(type);

    return commandObject;
}