//
// Created by Logan Kline on 10/10/26.
//

#include "../include/TelemetrySerializer.hpp"
#include <array>
#include <bit>

std::array<std::uint8_t, 44> TelemetrySerializer::Serialize(const Telemetry& telemetry) {

    std::array<std::uint8_t, 44> bytes{};

    for (int i = 0; i < 4; i++) {
        bytes[i] = (telemetry.sequence_number >> (24 - i * 8)) & 0xFF;
    }

    auto timestampBits = std::bit_cast<std::uint64_t>(telemetry.timestamp);
    for (int i = 0; i < 8; i++) {
        bytes[4 + i] = (timestampBits >> (56 - i * 8)) & 0xFF;
    }

    auto altitudeBits = std::bit_cast<std::uint64_t>(telemetry.altitude);
    for (int i = 0; i < 8; i++) {
        bytes[12 + i] = (altitudeBits >> (56 - i * 8)) & 0xFF;
    }

    auto speedBits = std::bit_cast<std::uint64_t>(telemetry.speed);
    for (int i = 0; i < 8; i++) {
        bytes[20 + i] = (speedBits >> (56 - i * 8)) & 0xFF;
    }

    auto batteryBits = std::bit_cast<std::uint64_t>(telemetry.battery);
    for (int i = 0; i < 8; i++) {
        bytes[28 + i] = (batteryBits >> (56 - i * 8)) & 0xFF;
    }

    auto temperatureBits = std::bit_cast<std::uint64_t>(telemetry.temperature);
    for (int i = 0; i < 8; i++) {
        bytes[36 + i] = (temperatureBits >> (56 - i * 8)) & 0xFF;
    }


    return bytes;
}

// Telemetry TelemetrySerializer::Deserializer(const std::array<std::uint8_t, 44>& data) {};