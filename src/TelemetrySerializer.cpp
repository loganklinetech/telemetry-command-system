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

Telemetry TelemetrySerializer::Deserialize(const std::array<std::uint8_t, 44>& data) {

    Telemetry telemetry{};

    std::uint32_t sequence_number = 0;
    for (int i = 0; i < 4; i++) {
        sequence_number |= static_cast<std::uint32_t>(data[i]) << (24 - i * 8);
    }
    telemetry.sequence_number = sequence_number;

    std::uint64_t timestamp_bits = 0;
    for (int i = 0; i < 8; i++) {
        timestamp_bits |= static_cast<std::uint64_t>(data[4 + i]) << (56 - i * 8);
    }
    telemetry.timestamp= std::bit_cast<double>(timestamp_bits);

    std::uint64_t altitude_bits = 0;
    for (int i = 0; i < 8; i++) {
        altitude_bits |= static_cast<std::uint64_t>(data[12 + i]) << (56 - i * 8);
    }
    telemetry.altitude = std::bit_cast<double>(altitude_bits);

    std::uint64_t speed_bits = 0;
    for (int i = 0; i < 8; i++) {
        speed_bits |= static_cast<std::uint64_t>(data[20 + i]) << (56 - i * 8);
    }
    telemetry.speed = std::bit_cast<double>(speed_bits);

    std::uint64_t battery_bits = 0;
    for (int i = 0; i < 8; i++) {
        battery_bits |= static_cast<std::uint64_t>(data[28 + i]) << (56 - i * 8);
    }
    telemetry.battery = std::bit_cast<double>(battery_bits);

    std::uint64_t temperature_bits = 0;
    for (int i = 0; i < 8; i++) {
        temperature_bits |= static_cast<std::uint64_t>(data[36 + i]) << (56 - i * 8);
    }
    telemetry.temperature = std::bit_cast<double>(temperature_bits);

    return telemetry;
}