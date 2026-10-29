//
// Created by Logan Kline on 10/24/26.
//

#include "VehicleClient.hpp"

#include <algorithm>
#include <iostream>
#include <ostream>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <TelemetrySerializer.hpp>
#include <cerrno>
#include "CommandSerializer.hpp"

VehicleClient::VehicleClient() = default;

bool VehicleClient::Connect() {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        return false;
    }

    SocketHandle local_socket = SocketHandle(fd);

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(5050);

    int inet = inet_pton(AF_INET, "127.0.0.1", &address.sin_addr);
    if (inet != 1) {
        return false;
    }
    int connectResults = connect(fd, (struct sockaddr*)&address, sizeof(address));

    if (connectResults < 0) {
        perror("vehicle connection failed");
        return false;
    }

    socket_ = std::move(local_socket);
    return true;

}

bool VehicleClient::SendTelemetry(const Telemetry &telemetry) {
    if (!socket_.IsValid()) {
        return false;
    }

    std::array<std::uint8_t, 44> bytes = TelemetrySerializer::Serialize(telemetry);

    std::size_t total_sent = 0;

    while (total_sent < bytes.size()) {

        ssize_t results = send(socket_.Get(), bytes.data() + total_sent, bytes.size() - total_sent, 0);

        if (results <= 0) {
            return false;
        }
        total_sent += static_cast<std::size_t>(results);
    }

    return true;
}

std::optional<Command> VehicleClient::ReceiveCommand() {

    if (!socket_.IsValid()) {
        return std::nullopt;
    }


        std::array<uint8_t, 8> buffer{};

        size_t bytesReceived = 0;
        while (bytesReceived < buffer.size()) {
            ssize_t bytesRead = recv(socket_.Get(), buffer.data() + bytesReceived, buffer.size() - bytesReceived, 0);

            if (bytesRead > 0) {
                bytesReceived += static_cast<std::size_t>(bytesRead);
            } else if (bytesRead == 0) {
                return std::nullopt;
            } else {
                if (errno == EINTR) {
                    continue;
                }

                return std::nullopt;
            }
        }

        Command command = CommandSerializer::Deserialize(buffer);
        return command;


}