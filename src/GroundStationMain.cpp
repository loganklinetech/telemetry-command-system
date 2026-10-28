//
// Created by Logan Kline on 10/21/26.
//

#include <iostream>
#include <unistd.h>

#include "GroundStationServer.hpp"
#include <sys/socket.h>
#include "TelemetrySerializer.hpp"
#include "Telemetry.hpp"

int main() {

    GroundStationServer server;

    if (server.StartListening()) {
        std::cout << "GroundStation started." << std::endl;

        std::cout << "Waiting for vehicle connection..." << std::endl;

        SocketHandle socketHandle = server.AcceptConnection();

        if (socketHandle.IsValid()) {
            std::cout << "GroundStation accepted." << std::endl;
            while (true) {
                std::array<std::uint8_t, 44> buffer{};

                size_t bytesReceived = 0;

                while (bytesReceived < buffer.size()) {


                    ssize_t bytesRead = recv(socketHandle.Get(), buffer.data() + bytesReceived, buffer.size() - bytesReceived, 0);

                    if (bytesRead > 0) {
                        bytesReceived += bytesRead;
                    } else if (bytesRead == 0) {
                        std::cout << "Connection closed." << std::endl;
                        break;
                    } else {
                        std::cerr << "Error reading from socket." << std::endl;
                        break;
                    }

                }

                if (bytesReceived < buffer.size()) {
                    break;
                }

                if (bytesReceived == buffer.size()) {
                    Telemetry telemetry = TelemetrySerializer::Deserialize(buffer);
                    std::cout << "Vehicle Telemetry" << '\n';
                    std::cout << "-----------------" << '\n';
                    std::cout << "Sequence Number: " << telemetry.sequence_number << '\n';
                    std::cout << "Timestamp: " << telemetry.timestamp << '\n';
                    std::cout << "Altitude: " << telemetry.altitude << " m"<< '\n';
                    std::cout << "Speed: " << telemetry.speed << " m/s" << '\n';
                    std::cout << "Battery: " << telemetry.battery << " %" << '\n';
                    std::cout << "Temperature: " << telemetry.temperature << " C" << '\n';
                }


                // std::cin.get();
            }
        }
    } else {
        std::cerr << "GroundStation failed." << std::endl;
    }


    return 0;
}
