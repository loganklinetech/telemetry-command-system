//
// Created by Logan Kline on 10/24/26.
//

#pragma once

#ifndef TELEMETRY_COMMAND_SYSTEM_VEHICLECLIENT_HPP
#define TELEMETRY_COMMAND_SYSTEM_VEHICLECLIENT_HPP

#endif //TELEMETRY_COMMAND_SYSTEM_VEHICLECLIENT_HPP

#include   <SocketHandle.hpp>

class VehicleClient {
    public:
        VehicleClient();
        bool Connect();
    private:
        SocketHandle socket_;
};
