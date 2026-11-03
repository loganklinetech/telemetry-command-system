//
// Created by Logan Kline on 11/3/26.
//

#include "AcknowledgmentSerializer.hpp"
#include <stdexcept>


std::array<uint8_t, 8> AcknowledgmentSerializer::Serialize(const Acknowledgment& acknowledgment) {
    std::array<uint8_t, 8> bytes {};

    for (int i = 0; i < 4; i++) {
        bytes[i] = acknowledgment.sequence_number >> (24 - i * 8) & 0xff;
    }

    auto acknowledgmentBits = static_cast<std::uint32_t>(acknowledgment.status);
    for (int i = 0; i < 4; i++) {
        bytes[4 + i] = acknowledgmentBits >> (24 - i * 8) & 0xff;
    }

    return bytes;
}

Acknowledgment AcknowledgmentSerializer::Deserialize(const std::array<uint8_t, 8>& acknowledgment) {

    Acknowledgment acknowledgmentObject {};


    std::uint32_t sequence_number = 0;
    for (int i = 0; i < 4; i++) {
        sequence_number |= static_cast<std::uint32_t>(acknowledgment[i]) << (24 - i * 8);
    }
    acknowledgmentObject.sequence_number = sequence_number;

    std::uint32_t status = 0;
    for (int i = 0; i < 4; i++) {
        status |= static_cast<std::uint32_t>(acknowledgment[4 + i]) << (24 - i * 8);
    }

    if (status != 0 && status != 1) {
        throw std::invalid_argument("Invalid acknowledgment status");
    }

    acknowledgmentObject.status = static_cast<AcknowledgmentStatus>(status);

    return acknowledgmentObject;

}