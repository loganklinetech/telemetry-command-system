//
// Created by Logan Kline on 11/3/26.
//
#include <gtest/gtest.h>

#include "Acknowledgment.hpp"
#include "AcknowledgmentSerializer.hpp"
#include "MessageHeader.hpp"
#include "MessageHeaderSerializer.hpp"

TEST(AcknowledgmentSerializerTest, Roundtrip) {
    Acknowledgment ack;
    ack.sequence_number = 1;
    ack.status = AcknowledgmentStatus::SUCCESS;

    auto bytes = AcknowledgmentSerializer::Serialize(ack);
    auto result  = AcknowledgmentSerializer::Deserialize(bytes);

    EXPECT_EQ(ack.sequence_number, result.sequence_number);
    EXPECT_EQ(ack.status, result.status);
}

TEST(AcknowledgmentSerializerTest, ByteOrder) {
    Acknowledgment ack;

    ack.sequence_number = 0x12345678;
    ack.status = AcknowledgmentStatus::SUCCESS;

    auto bytes = AcknowledgmentSerializer::Serialize(ack);

    EXPECT_EQ(bytes[0], 0x12);
    EXPECT_EQ(bytes[1], 0x34);
    EXPECT_EQ(bytes[2], 0x56);
    EXPECT_EQ(bytes[3], 0x78);
    EXPECT_EQ(bytes[4], 0x00);
    EXPECT_EQ(bytes[5], 0x00);
    EXPECT_EQ(bytes[6], 0x00);
    EXPECT_EQ(bytes[7], 0x00);

}

TEST(AcknowledgmentSerializerTest, InvalidStatus) {
    std::array<uint8_t, 8> bytes{};

    bytes[7] = 2;

    EXPECT_THROW(AcknowledgmentSerializer::Deserialize(bytes), std::invalid_argument);
}

TEST(MessageHeaderSerializerTest, RoundTrip) {
    MessageHeader message;

    message.type = MessageType::ACK;
    message.payloadLength = 8;

    auto bytes = MessageHeaderSerializer::Serialize(message);
    auto result = MessageHeaderSerializer::Deserialize(bytes);

    EXPECT_EQ(message.type, result.type);
    EXPECT_EQ(message.payloadLength, result.payloadLength);

}

TEST(MessageHeaderSerializerTest, InvalidPayloadLength) {

    std::array<uint8_t, 8> bytes{};

    bytes[3] = 1;
    bytes[7] = 100;

    EXPECT_THROW(MessageHeaderSerializer::Deserialize(bytes), std::invalid_argument);

}

TEST(MessageHeaderSerializerTest, InvalidMessageType) {
    std::array<uint8_t, 8> bytes{};

    bytes[3] = 99;
    bytes[7] = 8;

    EXPECT_THROW(MessageHeaderSerializer::Deserialize(bytes), std::invalid_argument);

}