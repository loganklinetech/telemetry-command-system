//
// Created by Logan Kline on 10/24/26.
//

#pragma once

#include <array>
#include   <SocketHandle.hpp>
#include <Telemetry.hpp>
#include <optional>
#include "Command.hpp"



#include "Command.hpp"

class VehicleClient {
    public:
        VehicleClient();
        bool Connect();
        bool SendTelemetry(const Telemetry& telemetry);
        std::optional<Command> ReceiveCommand();
    private:
        SocketHandle socket_;
};
