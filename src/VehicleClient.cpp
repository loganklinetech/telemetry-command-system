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
#include <poll.h>
#include <stdexcept>
#include <utility>

#include "AcknowledgmentSerializer.hpp"
#include "MessageHeader.hpp"
#include "MessageHeaderSerializer.hpp"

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

    MessageHeader header {};
    header.type = MessageType::TELEMETRY;
    header.payloadLength = 44;

    auto headerBytes = MessageHeaderSerializer::Serialize(header);

    std::size_t bytesSent = 0;

    while (bytesSent < headerBytes.size()) {

        ssize_t headerResults = send(socket_.Get(), headerBytes.data() + bytesSent, headerBytes.size() - bytesSent, 0);

        if (headerResults < 0) {
            if (errno == EINTR) {
                continue;
            }
            return false;
        }

        if (headerResults == 0) {
            return false;
        }

        bytesSent += static_cast<std::size_t>(headerResults);
    }


    std::size_t total_sent = 0;

    while (total_sent < bytes.size()) {

        ssize_t results = send(socket_.Get(), bytes.data() + total_sent, bytes.size() - total_sent, 0);

        if (results < 0) {
            if (errno == EINTR) {
                continue;
            }
            return false;
        }

        if (results == 0) {
            return false;
        }

        total_sent += static_cast<std::size_t>(results);
    }

    return true;
}

void VehicleClient::SendAcknowledgment(const Acknowledgment &acknowledgment) {
    std::array<std::uint8_t, 8> bytes = AcknowledgmentSerializer::Serialize(acknowledgment);

    MessageHeader header {};
    header.type = MessageType::ACK;
    header.payloadLength = 8;

    auto headerBytes = MessageHeaderSerializer::Serialize(header);
    std::size_t headerBytesSent = 0;

    while (headerBytesSent < headerBytes.size()) {
        ssize_t headerResults = send(socket_.Get(), headerBytes.data() + headerBytesSent, headerBytes.size() - headerBytesSent, 0);

        if (headerResults == 0) {
            throw std::runtime_error("Failed to send ACK header");
        }
        if (headerResults < 0) {
            if (errno == EINTR) {
                continue;
            }
            throw std::runtime_error("Failed to send ACK header");
        }

        headerBytesSent += static_cast<std::size_t>(headerResults);
    }

    std::size_t bytesSent = 0;

    while (bytesSent < bytes.size()) {
        ssize_t results = send(socket_.Get(), bytes.data() + bytesSent, bytes.size() - bytesSent, 0);

        if (results == 0) {
           throw std::runtime_error("Failed to send acknowledgment");
        } else if (results < 0) {
            if (errno == EINTR) {
                continue;
            }
            throw std::runtime_error("Failed to send acknowledgment");
        } else {
            bytesSent += static_cast<std::size_t>(results);
        }
    }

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

std::optional<Command> VehicleClient::TryReceiveCommand() {
    if (!socket_.IsValid()) {
        throw std::runtime_error("vehicle socket is not connected");
    }

    pollfd pfd{};
    pfd.fd = socket_.Get();
    pfd.events = POLLIN;

    int result = poll(&pfd, 1, 0);

    if (result < 0) {
        if (errno == EINTR) {
            return std::nullopt;
        }
        throw std::runtime_error("poll failed");
    }

    if (result == 0) {
        return std::nullopt;
    }

    if (pfd.revents & (POLLERR | POLLNVAL)) {
        throw std::runtime_error("socket error");
    }

    if (!(pfd.revents & (POLLIN | POLLHUP))) {
        return std::nullopt;
    }

    if (headerBytesReceived_ < headerBuffer_.size()) {

        ssize_t bytesRead = recv(socket_.Get(), headerBuffer_.data() + headerBytesReceived_, headerBuffer_.size() - headerBytesReceived_, MSG_DONTWAIT);


        if (bytesRead > 0) {
            headerBytesReceived_ += static_cast<std::size_t>(bytesRead);

            if (headerBytesReceived_ == headerBuffer_.size()) {

                MessageHeader header = MessageHeaderSerializer::Deserialize(headerBuffer_);

                if (header.type != MessageType::COMMAND|| header.payloadLength != 8) {
                    throw std::runtime_error("Invalid command header");
                }
            }
            return std::nullopt;
        }

        if (bytesRead == 0) {
            throw std::runtime_error("Ground station disconnected");
        }

        if (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK) {
            return std::nullopt;
        }

        throw std::runtime_error("Failed to receive command header");

    }



    ssize_t bytesRead = recv(socket_.Get(), commandBuffer_.data() + commandBytesReceived_, commandBuffer_.size() - commandBytesReceived_, MSG_DONTWAIT);

    if (bytesRead > 0) {
        commandBytesReceived_ += static_cast<std::size_t>(bytesRead);

        if (commandBytesReceived_ == commandBuffer_.size()) {
            Command command = CommandSerializer::Deserialize(commandBuffer_);

            headerBytesReceived_ = 0;
            commandBytesReceived_ = 0;

            return command;
        }
        return std::nullopt;
    }
    if (bytesRead == 0) {
        throw std::runtime_error("Ground station disconnected");
    }

    if (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR) {
        return std::nullopt;
    }

    throw std::runtime_error("Failed to receive command");
}

VehicleClient::VehicleClient(SocketHandle socket) : socket_ {std::move(socket)} {}