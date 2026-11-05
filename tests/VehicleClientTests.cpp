//
// Created by Logan Kline on 10/29/26.
//

#include <gtest/gtest.h>

#include "VehicleClient.hpp"
#include "Command.hpp"
#include "CommandSerializer.hpp"
#include "SocketHandle.hpp"
#include "MessageHeader.hpp"
#include "MessageHeaderSerializer.hpp"

#include <sys/socket.h>
#include <array>
#include <cstdint>
#include <stdexcept>
#include <utility>

// Test 1: No command available
TEST(VehicleClientTest, NoCommandAvailable) {
    int fds[2];
    ASSERT_EQ(socketpair(AF_UNIX, SOCK_STREAM, 0, fds), 0);

    SocketHandle groundStation(fds[0]);
    VehicleClient vehicle{SocketHandle(fds[1])};

    std::optional<Command> command = vehicle.TryReceiveCommand();

    EXPECT_FALSE(command.has_value());
}

// Test 2: Complete command reception
TEST(VehicleClientTest, CompleteCommandReception) {
    int fds[2];
    ASSERT_EQ(socketpair(AF_UNIX, SOCK_STREAM, 0, fds), 0);

    SocketHandle groundStation(fds[0]);
    VehicleClient vehicle{SocketHandle(fds[1])};

    Command original{1, CommandType::START};
    auto bytes = CommandSerializer::Serialize(original);


    MessageHeader header{MessageType::COMMAND, 8};
    auto headerBytes = MessageHeaderSerializer::Serialize(header);

    ASSERT_EQ(send(groundStation.Get(), headerBytes.data(), headerBytes.size(), 0), static_cast<ssize_t>(headerBytes.size()));

    ASSERT_EQ(
        send(groundStation.Get(), bytes.data(), bytes.size(), 0),
        static_cast<ssize_t>(bytes.size())
    );

    EXPECT_FALSE(vehicle.TryReceiveCommand().has_value());

    std::optional<Command> received = vehicle.TryReceiveCommand();

    ASSERT_TRUE(received.has_value());
    EXPECT_EQ(received->sequence_number, 1u);
    EXPECT_EQ(received->type, CommandType::START);
}

// Test 3: Partial command reception
TEST(VehicleClientTest, PartialCommandReception) {
    int fds[2];
    ASSERT_EQ(socketpair(AF_UNIX, SOCK_STREAM, 0, fds), 0);

    SocketHandle groundStation(fds[0]);
    VehicleClient vehicle{SocketHandle(fds[1])};

    Command original{2, CommandType::STOP};
    auto bytes = CommandSerializer::Serialize(original);

    MessageHeader header{MessageType::COMMAND, 8};
    auto headerBytes = MessageHeaderSerializer::Serialize(header);

    ASSERT_EQ(send(groundStation.Get(), headerBytes.data(), 3, 0), 3);

    // Send the first 3 bytes.
    // ASSERT_EQ(
    //     send(groundStation.Get(), bytes.data(), 3, 0),
    //     3
    // );

    std::optional<Command> partial = vehicle.TryReceiveCommand();

    EXPECT_FALSE(partial.has_value());


    ASSERT_EQ(send(groundStation.Get(), headerBytes.data() + 3, 5, 0), 5);

    EXPECT_FALSE(vehicle.TryReceiveCommand().has_value());

    ASSERT_EQ(
       send(groundStation.Get(), bytes.data(), 3, 0),
       3
    );

    EXPECT_FALSE(vehicle.TryReceiveCommand().has_value());

    // Send the remaining 5 bytes.
    ASSERT_EQ(
        send(groundStation.Get(), bytes.data() + 3, 5, 0),
        5
    );

    std::optional<Command> received = vehicle.TryReceiveCommand();

    ASSERT_TRUE(received.has_value());
    EXPECT_EQ(received->sequence_number, 2u);
    EXPECT_EQ(received->type, CommandType::STOP);
}

// Test 4: Ground station disconnection
TEST(VehicleClientTest, GroundStationDisconnection) {
    int fds[2];
    ASSERT_EQ(socketpair(AF_UNIX, SOCK_STREAM, 0, fds), 0);

    VehicleClient vehicle{SocketHandle(fds[1])};

    // Close the ground station end.
    {
        SocketHandle groundStation(fds[0]);
    }

    EXPECT_THROW(vehicle.TryReceiveCommand(), std::runtime_error);
}


