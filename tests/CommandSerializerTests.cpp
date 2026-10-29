//
// Created by Logan Kline on 10/28/26.
//

#include "Command.hpp"
#include "CommandSerializer.hpp"
#include <cassert>
#include <gtest/gtest.h>

TEST(CommandSerializerTest, StartCommand) {
    Command command;
    command.sequence_number = 1;
    command.type = CommandType::START;

    auto bytes = CommandSerializer::Serialize(command);
    auto result = CommandSerializer::Deserialize(bytes);

    EXPECT_EQ(result.sequence_number, command.sequence_number);
    EXPECT_EQ(result.type, command.type);
}

TEST(CommandSerializerTest, StopCommand) {
    Command command;
    command.sequence_number = 2;
    command.type = CommandType::STOP;

    auto bytes = CommandSerializer::Serialize(command);
    auto result = CommandSerializer::Deserialize(bytes);

    EXPECT_EQ(result.sequence_number, command.sequence_number);
    EXPECT_EQ(result.type, command.type);
}

TEST(CommandSerializerTest, ResetCommand) {
    Command command;
    command.sequence_number = 3;
    command.type = CommandType::RESET;

    auto bytes = CommandSerializer::Serialize(command);
    auto result = CommandSerializer::Deserialize(bytes);

    EXPECT_EQ(result.sequence_number, command.sequence_number);
    EXPECT_EQ(result.type, command.type);
}

TEST(CommandSerializerTest, InvalidCommand) {
    std::array<uint8_t, 8> bytes {};

    bytes[7] = 99;

    EXPECT_THROW(CommandSerializer::Deserialize(bytes), std::invalid_argument);
}