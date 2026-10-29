//
// Created by Logan Kline on 10/24/26.
//

#include "VehicleClient.hpp"

#include <algorithm>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <TelemetrySerializer.hpp>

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
