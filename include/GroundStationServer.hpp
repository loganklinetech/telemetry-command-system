//
// Created by Logan Kline on 10/21/26.
//
#pragma once
#include <SocketHandle.hpp>


#ifndef TELEMETRY_COMMAND_SYSTEM_GROUNDSTATIONSERVER_HPP
#define TELEMETRY_COMMAND_SYSTEM_GROUNDSTATIONSERVER_HPP

#endif //TELEMETRY_COMMAND_SYSTEM_GROUNDSTATIONSERVER_HPP

class GroundStationServer {
    public:
        GroundStationServer();
        bool StartListening();
        SocketHandle AcceptConnection();
    private:
        SocketHandle listening_socket_;
};