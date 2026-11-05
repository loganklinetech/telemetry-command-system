//
// Created by Logan Kline on 11/5/26.
//

#include "MessageHeaderSerializer.hpp"
#include <array>
#include <stdexcept>

std::array<std::uint8_t, 8> MessageHeaderSerializer::Serialize(const MessageHeader& header) {

    std::array<std::uint8_t, 8> bytes {};

    auto typeBits = static_cast<std::uint32_t>(header.type);
    for (int i = 0; i < 4; i++) {
        bytes[i] = typeBits >> (24 - i * 8) & 0xFF;
    }

    for (int i = 0; i < 4; i++) {
        bytes[4 + i] = header.payloadLength >> (24 - i * 8) & 0xFF;
    }

    return bytes;
}

MessageHeader MessageHeaderSerializer::Deserialize(const std::array<std::uint8_t, 8>& bytes) {
    MessageHeader headerObject {};

    std::uint32_t type = 0;
    for (int i = 0; i < 4; i++) {
        type |= static_cast<std::uint32_t>(bytes[i]) << (24 - i * 8);
    }
    headerObject.type = static_cast<MessageType>(type);

    std::uint32_t payloadLength = 0;
    for (int i = 0; i < 4; i++) {
        payloadLength |= static_cast<std::uint32_t>(bytes[4 + i]) << (24 - i * 8);
    }
    headerObject.payloadLength = payloadLength;



    switch (headerObject.type) {

        case MessageType::TELEMETRY:
            if (headerObject.payloadLength != 44) {
                throw std::invalid_argument("Invalid TELEMETRY payload length");
            }
            break;
        case MessageType::COMMAND:
            if (headerObject.payloadLength != 8) {
                throw std::invalid_argument("Invalid COMMAND payload length");
            }
            break;
        case MessageType::ACK:
            if (headerObject.payloadLength != 8) {
                throw std::invalid_argument("Invalid ACK payload length");
            }
            break;
        default:
            throw std::invalid_argument("Invalid message type");

    }

    return headerObject;

}