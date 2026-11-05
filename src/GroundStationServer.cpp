//
// Created by Logan Kline on 10/21/26.
//

#include "../include/GroundStationServer.hpp"
#include <iostream>
#include <functional>


#include <GroundStationServer.hpp>
#include <CommandSerializer.hpp>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <cerrno>
#include <poll.h>
#include <algorithm>

#include "Acknowledgment.hpp"
#include "AcknowledgmentSerializer.hpp"
#include "MessageHeader.hpp"
#include "MessageHeaderSerializer.hpp"


GroundStationServer::GroundStationServer() = default;

bool GroundStationServer::StartListening() {
  int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        return false;
    }
    SocketHandle socket1 = SocketHandle(fd);


    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(5050);
    int inet = inet_pton(AF_INET, "127.0.0.1", &address.sin_addr);
    if (inet != 1) {
        return false;
    }

    int binded = bind(fd, reinterpret_cast<sockaddr *>(&address), sizeof(address));
    if (binded < 0) {
        perror("bind failed");
        return false;
    }



    int listened = listen(fd, 5);
    if (listened < 0) {
        return false;
    }
    listening_socket_ = std::move(socket1);
    return listened == 0;
}

SocketHandle GroundStationServer::AcceptConnection() {

    int client_fd = accept(listening_socket_.Get(), nullptr, nullptr);

    if (client_fd < 0) {
        return SocketHandle();
    } else {
        SocketHandle client_socket = SocketHandle(client_fd);
        return client_socket;
    }
}


bool GroundStationServer::SendCommand(int clientSocket, const Command &command) {


    int enabled = 1;

    if (setsockopt(clientSocket, SOL_SOCKET, SO_NOSIGPIPE, &enabled, sizeof(enabled)) == -1) {
        return false;
    }



    std::array<uint8_t, 8> commandBytes = CommandSerializer::Serialize(command);


    MessageHeader header{};
    header.type = MessageType::COMMAND;
    header.payloadLength = 8;

    auto headerBytes = MessageHeaderSerializer::Serialize(header);

    std::size_t bytesSent = 0;

    while (bytesSent < headerBytes.size()) {

        ssize_t headerResults = send(clientSocket, headerBytes.data() + bytesSent, headerBytes.size() - bytesSent, 0);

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


    std::size_t totalCommandSent = 0;

    while (totalCommandSent < commandBytes.size()) {

        ssize_t commandResults = send(clientSocket, commandBytes.data() + totalCommandSent, commandBytes.size() - totalCommandSent, 0);

        if (commandResults == -1 && errno == EINTR) {
            continue;
        }

        if (commandResults == -1) {
            return false;
        }

        if (commandResults == 0) {
            return false;
        }

        totalCommandSent += static_cast<std::size_t>(commandResults);

    }

    return true;

}

bool GroundStationServer::ReceiveAcknowledgment(int clientSocket, std::uint32_t expectedSequence) {
    // std::array<std::uint8_t, 8> buffer {};
    // std::size_t bytesReceived = 0;

    using Clock = std::chrono::steady_clock;
    auto deadline = Clock::now() + std::chrono::seconds(2);

    while (Clock::now() < deadline) {

        auto remaining = std::chrono::duration_cast<std::chrono::milliseconds>(deadline - Clock::now());

        ReceivedMessage message {};

        if (!ReceiveMessage(clientSocket, message, static_cast<int>(remaining.count()))) {
            return false;
        }

        if (message.type == MessageType::TELEMETRY) {
            continue;
        }

        if (message.type != MessageType::ACK || message.payload.size() != 8) {
            return false;
        }

        std::array<std::uint8_t, 8> buffer {};

        std::copy(message.payload.begin(), message.payload.end(), buffer.begin());

        try {
            Acknowledgment acknowledgment = AcknowledgmentSerializer::Deserialize(buffer);

            return acknowledgment.sequence_number == expectedSequence && acknowledgment.status == AcknowledgmentStatus::SUCCESS;
        } catch (const std::invalid_argument&) {
            return false;
        }
    }

    return false;




    /* COMMENTED OUT TO PRESERVE OLD SOLUTION

    while (bytesReceived < buffer.size()) {
        // poll code
        auto remaining = std::chrono::duration_cast<std::chrono::milliseconds>(deadline - Clock::now());

        if (remaining.count() <= 0) {
            return false;
        }

        pollfd pfd {};
        pfd.fd = clientSocket;
        pfd.events = POLLIN;

        int result = poll(&pfd, 1, static_cast<int>(remaining.count()));

        if (result == 0) {
            return false;
        }
        if (result < 0) {
            if (errno == EINTR) {
                continue;
            }
            return false;
        }
        if (pfd.revents & (POLLERR | POLLNVAL)) {
            return false;
        }

        if (!(pfd.revents & POLLIN)) {
            return false;
        }

        // byte code

        ssize_t bytes = recv(clientSocket, buffer.data() + bytesReceived, buffer.size() - bytesReceived, MSG_DONTWAIT);

        // if (bytes == -1) {
        //     if (errno == EINTR) {
        //         continue;
        //     }
        //     return false;
        // } else if (bytes == 0) {
        //     return false;
        // } else {
        //     bytesReceived += static_cast<std::size_t>(bytes);
        // }
        if (bytes < 0) {
            if (errno == EINTR ||
                errno == EAGAIN ||
                errno == EWOULDBLOCK) {
                continue;
            }
            return false;
        } if (bytes == 0) {
            return false;
        }
        bytesReceived += static_cast<std::size_t>(bytes);

    }

    try {
        Acknowledgment acknowledgment = AcknowledgmentSerializer::Deserialize(buffer);

        return acknowledgment.sequence_number == expectedSequence   &&  acknowledgment.status == AcknowledgmentStatus::SUCCESS;
    } catch (const std::invalid_argument&) {
        return false;
    }

    // Acknowledgment acknowledgment = AcknowledgmentSerializer::Deserialize(buffer);
    //
    // if (acknowledgment.sequence_number == expectedSequence   &&  acknowledgment.status == AcknowledgmentStatus::SUCCESS) {
    //     return true;
    // } else {
    //     return false;
    // }
    */
}

bool GroundStationServer::ReceiveMessage(int clientSocket, ReceivedMessage &message, int timeoutMs) {

    using Clock = std::chrono::steady_clock;
    auto deadline = Clock::now() + std::chrono::milliseconds(timeoutMs);

    auto receiveExact = [&](std::uint8_t* data, std::size_t size) -> bool {
        std::size_t received = 0;

        while (received < size) {
            auto remaining = std::chrono::duration_cast<std::chrono::milliseconds>(deadline - Clock::now());

            if (remaining.count() <= 0) {
                return false;
            }

            pollfd pfd {};
            pfd.fd = clientSocket;
            pfd.events = POLLIN;

            int result = poll(&pfd, 1, static_cast<int>(remaining.count()));

            if (result < 0) {
                if (errno == EINTR) {
                    continue;
                }
                return false;
            }

            if (result == 0) {
                return false;
            }

            if (pfd.revents & (POLLERR | POLLNVAL)) {
                return false;
            }

            if (!(pfd.revents & (POLLIN | POLLHUP))) {
                return false;
            }

            ssize_t bytes = recv(clientSocket, data + received, size - received, MSG_DONTWAIT);

            if (bytes > 0) {
                received += static_cast<std::size_t>(bytes);
            } else if (bytes == 0) {
                return false;
            } else if (errno != EINTR && errno != EAGAIN && errno != EWOULDBLOCK) {
                return false;
            }
        }
        return true;
    };

    std::array<std::uint8_t, 8> headerBytes {};

    if (!receiveExact(headerBytes.data(), headerBytes.size())) {
        return false;
    }

    MessageHeader header {};

    try {
        header = MessageHeaderSerializer::Deserialize(headerBytes);
    } catch (const std::invalid_argument&) {
        return false;
    }

    message.type = header.type;
    message.payload.resize(header.payloadLength);

    return receiveExact(message.payload.data(), message.payload.size());

}
