//
// Created by Logan Kline on 10/24/26.
//

#pragma once

#include   <SocketHandle.hpp>
#include <Telemetry.hpp>

class VehicleClient {
    public:
        VehicleClient();
        bool Connect();
        bool SendTelemetry(const Telemetry& telemetry);
    private:
        SocketHandle socket_;
};
