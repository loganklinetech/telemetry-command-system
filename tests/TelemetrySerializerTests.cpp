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

TEST(TelemetrySerializerTest, SequenceNumberBigEndian) {
    Telemetry original {};
    original.sequence_number = 16909060;

    auto bytes = TelemetrySerializer::Serialize(original);

    EXPECT_EQ(bytes[0], 1);
    EXPECT_EQ(bytes[1], 2);
    EXPECT_EQ(bytes[2], 3);
    EXPECT_EQ(bytes[3], 4);
}

TEST(TelemetrySerializerTest, TimstampBigEndian) {
    Telemetry original {};
    original.timestamp = 1.0;

    auto bytes = TelemetrySerializer::Serialize(original);

    std::array<std::uint8_t, 8> expected {
        0x3F, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };

    for (int i = 0; i < 8; i++) {
        EXPECT_EQ(bytes[4 + i], expected[i]);
    }

}

TEST(TelemetrySerializerTest, NegavitveDoubleBigEndian) {
    Telemetry original {};
    original.temperature = -1.0;

    auto bytes = TelemetrySerializer::Serialize(original);
    std::array<std::uint8_t, 8> expected {
        0xBF, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };

    for (int i = 0; i < 8; i++) {
        EXPECT_EQ(bytes[36 + i], expected[i]);
    }
}

TEST(TelemetrySerializerTest, SequenceNumberDeserialization) {
    std::array<std::uint8_t, 44> bytes {0};

    bytes[0] = 0x01;
    bytes[1] = 0x02;
    bytes[2] = 0x03;
    bytes[3] = 0x04;

    Telemetry deserialized = TelemetrySerializer::Deserialize(bytes);

    EXPECT_EQ(deserialized.sequence_number, 16909060);

}

TEST(TelemetrySerializerTest, TimestampDeserialization) {
    std::array<std::uint8_t, 44> bytes {0};

    bytes[4] = 0x3F;
    bytes[5] = 0xF0;
    bytes[6] = 0x00;
    bytes[7] = 0x00;
    bytes[8] = 0x00;
    bytes[9] = 0x00;
    bytes[10] = 0x00;
    bytes[11] = 0x00;

    Telemetry deserialized = TelemetrySerializer::Deserialize(bytes);

    EXPECT_EQ(deserialized.timestamp, 1.0);

}

TEST(TelemetrySerializerTest, NegativeDoubleDeserialization) {
    std::array<std::uint8_t, 44> bytes {0};

    bytes[36] = 0xBF;
    bytes[37] = 0xF0;
    bytes[38] = 0x00;
    bytes[39] = 0x00;
    bytes[40] = 0x00;
    bytes[41] = 0x00;
    bytes[42] = 0x00;
    bytes[43] = 0x00;

    Telemetry deserialized = TelemetrySerializer::Deserialize(bytes);

    EXPECT_EQ(deserialized.temperature, -1.0);
}

TEST(TelemetrySerializerTest, ComplexDoubleDeserialization) {
    std::array<std::uint8_t, 44> bytes {0};

    bytes[12] = 0x40;
    bytes[13] = 0x5E;
    bytes[14] = 0xDD;
    bytes[15] = 0x2F;
    bytes[16] = 0x1A;
    bytes[17] = 0x9F;
    bytes[18] = 0xBE;
    bytes[19] = 0x77;

    Telemetry deserialized = TelemetrySerializer::Deserialize(bytes);

    EXPECT_EQ(deserialized.altitude, 123.456);
}

TEST(TelemetrySerializerTest, MaximumSequenceNumber) {
    Telemetry original {};

    original.sequence_number = std::numeric_limits<uint32_t>::max();

    auto bytes = TelemetrySerializer::Serialize(original);

    std::array<std::uint8_t, 4> expected {
        0xFF, 0xFF, 0xFF, 0xFF
    };

    for (int i = 0; i < 4; i++) {
        EXPECT_EQ(bytes[i], expected[i]);
    }

    Telemetry deserialized = TelemetrySerializer::Deserialize(bytes);

    EXPECT_EQ(deserialized.sequence_number, original.sequence_number);
}

TEST(TelemetrySerializerest, ZeroValueTelemetry) {
    Telemetry original {};

    auto bytes = TelemetrySerializer::Serialize(original);

    for (int i = 0; i < 44; i++) {
        EXPECT_EQ(bytes[i], 0x00);
    }

    Telemetry deserialized = TelemetrySerializer::Deserialize(bytes);

    EXPECT_EQ(deserialized.sequence_number, 0);
    EXPECT_EQ(deserialized.timestamp, 0.0);
    EXPECT_EQ(deserialized.altitude, 0.0);
    EXPECT_EQ(deserialized.speed, 0.0);
    EXPECT_EQ(deserialized.battery, 0.0);
    EXPECT_EQ(deserialized.temperature, 0.0);
}