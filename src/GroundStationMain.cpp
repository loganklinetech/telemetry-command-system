//
// Created by Logan Kline on 10/21/26.
//

#include <iostream>
#include "GroundStationServer.hpp"
int main() {
    // std::cout << "Ground station starting...\n" << std::endl;

    GroundStationServer server;

    if (server.StartListening()) {
        std::cout << "GroundStation started." << std::endl;

        std::cout << "Waiting for vehicle connection..." << std::endl;

        SocketHandle socketHandle = server.AcceptConnection();

        if (socketHandle.IsValid()) {
            std::cout << "GroundStation accepted." << std::endl;
            std::cin.get();
        }


    } else {
        std::cerr << "GroundStation failed." << std::endl;
    }


    return 0;
}