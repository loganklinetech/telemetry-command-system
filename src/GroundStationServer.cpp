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
