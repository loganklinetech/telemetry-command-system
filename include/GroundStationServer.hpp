//
// Created by Logan Kline on 10/21/26.
//
#pragma once
#include <SocketHandle.hpp>
#include <Command.hpp>
#include <array>
#include <vector>
#include <cstdint>
#include "MessageHeader.hpp"


#ifndef TELEMETRY_COMMAND_SYSTEM_GROUNDSTATIONSERVER_HPP
#define TELEMETRY_COMMAND_SYSTEM_GROUNDSTATIONSERVER_HPP

struct ReceivedMessage {
    MessageType type;
    std::vector<std::uint8_t> payload;
};


class GroundStationServer {
    public:
        GroundStationServer();
        bool StartListening();
        SocketHandle AcceptConnection();
        bool SendCommand(int clientSocket, const Command& command);
        bool ReceiveAcknowledgment(int clientSocket, std::uint32_t expectedSequence);
        bool ReceiveMessage(int clientSocket, ReceivedMessage& message, int timeoutMs);
    private:
        SocketHandle listening_socket_;
};


#endif //TELEMETRY_COMMAND_SYSTEM_GROUNDSTATIONSERVER_HPP