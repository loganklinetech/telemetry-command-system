#pragma once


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