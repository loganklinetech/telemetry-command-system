//
// Created by Logan Kline on 10/24/26.
//

#pragma once


#include <SocketHandle.hpp>
#include <Telemetry.hpp>
#include "Command.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>

#include "Acknowledgment.hpp"


class VehicleClient {
    public:
        VehicleClient();
        explicit VehicleClient(SocketHandle socket);
        bool Connect();
        bool SendTelemetry(const Telemetry& telemetry);

        std::optional<Command> ReceiveCommand();
        std::optional<Command> TryReceiveCommand();

        void SendAcknowledgment(const Acknowledgment& acknowledgment);

    private:
        SocketHandle socket_;

        std::array<std::uint8_t, 8>headerBuffer_{};
        std::size_t headerBytesReceived_ = 0;

        std::array<std::uint8_t, 8> commandBuffer_{};
        std::size_t commandBytesReceived_ = 0;
};
