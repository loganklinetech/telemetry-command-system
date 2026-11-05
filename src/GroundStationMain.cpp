// //
// // Created by Logan Kline on 10/21/26.
// //
//
// #include <iostream>
// #include <unistd.h>
//
// #include "GroundStationServer.hpp"
// #include <sys/socket.h>
// #include "TelemetrySerializer.hpp"
// #include "Telemetry.hpp"
// #include "Command.hpp"
// #include "CommandSerializer.hpp"
//
// int main() {
//
//     GroundStationServer server;
//
//     if (server.StartListening()) {
//         std::cout << "GroundStation started." << std::endl;
//
//         std::cout << "Waiting for vehicle connection..." << std::endl;
//
//         SocketHandle socketHandle = server.AcceptConnection();
//
//
//
//
//
//         if (socketHandle.IsValid()) {
//
//             Command command {};
//
//             command.sequence_number = 1;
//             command.type = CommandType::START;
//
//             bool startCommand = server.SendCommand(socketHandle.Get(), command);
//
//             if (startCommand) {
//                 std::cout << "START command sent successfully." << std::endl;
//             } else {
//                 std::cerr << "Failed to send START command." << std::endl;
//                 return 1;
//             }
//
//             std::cout << "GroundStation accepted." << std::endl;
//             while (true) {
//                 std::array<std::uint8_t, 44> buffer{};
//
//                 size_t bytesReceived = 0;
//
//                 while (bytesReceived < buffer.size()) {
//
//
//                     ssize_t bytesRead = recv(socketHandle.Get(), buffer.data() + bytesReceived, buffer.size() - bytesReceived, 0);
//
//                     if (bytesRead > 0) {
//                         bytesReceived += bytesRead;
//                     } else if (bytesRead == 0) {
//                         std::cout << "Connection closed." << std::endl;
//                         break;
//                     } else {
//                         std::cerr << "Error reading from socket." << std::endl;
//                         break;
//                     }
//
//                 }
//
//                 if (bytesReceived < buffer.size()) {
//                     break;
//                 }
//
//                 if (bytesReceived == buffer.size()) {
//                     Telemetry telemetry = TelemetrySerializer::Deserialize(buffer);
//                     std::cout << "Vehicle Telemetry" << '\n';
//                     std::cout << "-----------------" << '\n';
//                     std::cout << "Sequence Number: " << telemetry.sequence_number << '\n';
//                     std::cout << "Timestamp: " << telemetry.timestamp << '\n';
//                     std::cout << "Altitude: " << telemetry.altitude << " m"<< '\n';
//                     std::cout << "Speed: " << telemetry.speed << " m/s" << '\n';
//                     std::cout << "Battery: " << telemetry.battery << " %" << '\n';
//                     std::cout << "Temperature: " << telemetry.temperature << " C" << '\n';
//                 }
//
//
//             }
//         } else {
//             std::cerr << "Failed to accept vehicle connection." << std::endl;
//             return 1;
//         }
//     } else {
//         std::cerr << "GroundStation failed." << std::endl;
//     }
//
//
//     return 0;
// }



#include <iostream>
#include <array>
#include <cstdint>
#include <cerrno>
#include <chrono>
#include <thread>
#include <poll.h>
#include <sys/socket.h>
#include <algorithm>

#include "GroundStationServer.hpp"
#include "TelemetrySerializer.hpp"
#include "Telemetry.hpp"
#include "Command.hpp"

// Receive one complete 44-byte telemetry frame.
// Returns false if the connection closes or an error occurs.
bool ReceiveTelemetry(GroundStationServer& server, int socket) {
    // std::array<std::uint8_t, 44> buffer{};
    // std::size_t bytesReceived = 0;
    //
    // while (bytesReceived < buffer.size()) {
    //     ssize_t bytesRead = recv(
    //         socket,
    //         buffer.data() + bytesReceived,
    //         buffer.size() - bytesReceived,
    //         0
    //     );
    //
    //     if (bytesRead > 0) {
    //         bytesReceived += static_cast<std::size_t>(bytesRead);
    //     } else if (bytesRead == 0) {
    //         std::cout << "Vehicle disconnected." << std::endl;
    //         return false;
    //     } else if (errno != EINTR) {
    //         std::cerr << "Telemetry reception failed." << std::endl;
    //         return false;
    //     }
    // }

    ReceivedMessage message;

    if (!server.ReceiveMessage(socket, message, 5000)) {
        std::cerr << "Telemetry reception failed.\n";
        return false;
    }

    if (message.type != MessageType::TELEMETRY || message.payload.size() != 44) {
        std::cerr << "Unexpected message type or payload size.\n";
        return false;
    }

    std::array<std::uint8_t, 44> buffer {};
    std::copy(message.payload.begin(), message.payload.end(), buffer.begin());

    Telemetry telemetry = TelemetrySerializer::Deserialize(buffer);

    std::cout << "\nVehicle Telemetry\n";
    std::cout << "-----------------\n";
    std::cout << "Sequence Number: " << telemetry.sequence_number << '\n';
    std::cout << "Timestamp: " << telemetry.timestamp << '\n';
    std::cout << "Altitude: " << telemetry.altitude << " m\n";
    std::cout << "Speed: " << telemetry.speed << " m/s\n";
    std::cout << "Battery: " << telemetry.battery << " %\n";
    std::cout << "Temperature: " << telemetry.temperature << " C\n";

    return true;
}

// Send a command to the vehicle.
bool SendVehicleCommand(
    GroundStationServer& server,
    int socket,
    std::uint32_t sequence,
    CommandType type,
    const char* name
) {
    Command command{};
    command.sequence_number = sequence;
    command.type = type;

    if (!server.SendCommand(socket, command)) {
        std::cerr << "Failed to send " << name << std::endl;
        return false;
    }
    if (!server.ReceiveAcknowledgment(socket, sequence)) {
        std::cerr << "Failed to receive acknowledgement.\n";
        return false;
    }
    std::cout << "\n>>> " << name << " command acknowledged (sequence " << sequence << ").\n";
    return true;
}

// Receive a specified number of telemetry frames.
bool ReceiveFrames(GroundStationServer& server, int socket, int count) {
    for (int i = 0; i < count; ++i) {
        if (!ReceiveTelemetry(server, socket)) {
            return false;
        }
    }
    return true;
}

// Check that telemetry stops after a STOP command.
// Allow an already-in-flight frame, then require silence.
bool VerifyStopped(GroundStationServer& server, int socket) {
    using Clock = std::chrono::steady_clock;

    // Give the vehicle time to process STOP.
    std::this_thread::sleep_for(std::chrono::milliseconds(250));

    // Drain any complete framed telemetry messages already in transit.
    // TCP is a byte stream, so read complete framed messages.
    while (true) {
        pollfd pfd{};
        pfd.fd = socket;
        pfd.events = POLLIN;

        int result = poll(&pfd, 1, 0);

        if (result < 0) {
            if (errno == EINTR) continue;
            return false;
        }

        if (result == 0) break;

        if (pfd.revents & (POLLERR | POLLHUP | POLLNVAL)) {
            return false;
        }

        if (pfd.revents & POLLIN) {
            std::cout << "Draining in-flight telemetry...\n";
            if (!ReceiveTelemetry(server, socket)) return false;
        }
    }

    // No telemetry should arrive during this observation window.
    auto deadline = Clock::now() + std::chrono::seconds(2);

    while (Clock::now() < deadline) {
        auto remaining = std::chrono::duration_cast<
            std::chrono::milliseconds
        >(deadline - Clock::now());

        int timeout = static_cast<int>(remaining.count());
        if (timeout <= 0) break;

        pollfd pfd{};
        pfd.fd = socket;
        pfd.events = POLLIN;

        int result = poll(&pfd, 1, timeout);

        if (result < 0) {
            if (errno == EINTR) continue;
            return false;
        }

        if (result == 0) break;

        if (pfd.revents != 0) {
            std::cerr << "Unexpected socket activity while stopped.\n";
            return false;
        }
    }

    std::cout << "STOP verified: no telemetry received for 2 seconds.\n";
    return true;
}

int main() {
    GroundStationServer server;

    if (!server.StartListening()) {
        std::cerr << "Failed to start ground station.\n";
        return 1;
    }

    std::cout << "Ground station started.\n";
    std::cout << "Waiting for vehicle connection...\n";

    SocketHandle vehicleSocket = server.AcceptConnection();

    if (!vehicleSocket.IsValid()) {
        std::cerr << "Failed to accept vehicle connection.\n";
        return 1;
    }

    int socket = vehicleSocket.Get();

    std::cout << "Vehicle connected.\n";

    // Phase 1: START
    if (!SendVehicleCommand(
        server, socket, 1, CommandType::START, "START"
    )) return 1;

    if (!ReceiveFrames(server, socket, 3)) return 1;

    // Phase 2: STOP
    if (!SendVehicleCommand(
        server, socket, 2, CommandType::STOP, "STOP"
    )) return 1;

    if (!VerifyStopped(server, socket)) return 1;

    // Phase 3: START again
    if (!SendVehicleCommand(
        server, socket, 3, CommandType::START, "START"
    )) return 1;

    if (!ReceiveFrames(server, socket, 3)) return 1;

    // Phase 4: RESET
    if (!SendVehicleCommand(
        server, socket, 4, CommandType::RESET, "RESET"
    )) return 1;

    if (!VerifyStopped(server, socket)) return 1;

    // Phase 5: START after RESET
    if (!SendVehicleCommand(
        server, socket, 5, CommandType::START, "START"
    )) return 1;

    if (!ReceiveFrames(server, socket, 3)) return 1;

    std::cout << "\nAll live command phases completed.\n";

    return 0;
}
