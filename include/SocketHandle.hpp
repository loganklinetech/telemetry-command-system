//
// Created by Logan Kline on 10/21/26.
//
#pragma once

#ifndef TELEMETRY_COMMAND_SYSTEM_SOCKETHANDLE_HPP
#define TELEMETRY_COMMAND_SYSTEM_SOCKETHANDLE_HPP

#endif //TELEMETRY_COMMAND_SYSTEM_SOCKETHANDLE_HPP


class SocketHandle {
    public:
        SocketHandle();
        explicit SocketHandle(int socket);
        ~SocketHandle();
        SocketHandle(const SocketHandle&) = delete;
        SocketHandle& operator=(const SocketHandle&) = delete;
        SocketHandle(SocketHandle&& other) noexcept;
        SocketHandle& operator=(SocketHandle&& other) noexcept;
        int Get() const;
        bool IsValid() const;
    private:
        int fd_ = -1;
};