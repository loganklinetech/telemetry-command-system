//
// Created by Logan Kline on 10/21/26.
//

#include <gtest/gtest.h>
#include "Telemetry.hpp"
#include "TelemetrySerializer.hpp"

TEST(TelemetrySerializerTest, RoundTripPreservesValues) {
    Telemetry original {};

    original.sequence_number = 42;
    original.timestamp = 123.456;
    original.altitude = 1500.75;
    original.speed = 250.25;
    original.battery = 85.5;
    original.temperature = 22.75;

    auto bytes = TelemetrySerializer::Serialize(original);

    Telemetry reconstructed = TelemetrySerializer::Deserialize(bytes);

    EXPECT_EQ(original.sequence_number, reconstructed.sequence_number);
    EXPECT_EQ(original.timestamp, reconstructed.timestamp);
    EXPECT_EQ(original.altitude, reconstructed.altitude);
    EXPECT_EQ(original.speed, reconstructed.speed);
    EXPECT_EQ(original.battery, reconstructed.battery);
    EXPECT_EQ(original.temperature, reconstructed.temperature);
}