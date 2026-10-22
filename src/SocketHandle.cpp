//
// Created by Logan Kline on 10/21/26.
//

#include "../include/SocketHandle.hpp"

#include <unistd.h>


SocketHandle::SocketHandle() = default;

SocketHandle::SocketHandle(int socket) {
    fd_ = socket;
}

SocketHandle::~SocketHandle() {
    if (fd_ >= 0) {
        ::close(fd_);
    }
}

SocketHandle::SocketHandle(SocketHandle&& other) noexcept {
    fd_ = other.fd_;
    other.fd_ = -1;
}

SocketHandle& SocketHandle::operator=(SocketHandle&& other) noexcept {
    if (this != &other) {
        if (fd_ >= 0) {
            ::close(fd_);
        }
        fd_ = other.fd_;
        other.fd_ = -1;
    }
    return *this;
}

int SocketHandle::Get() const {
    return fd_;
}

bool SocketHandle::IsValid() const {
    return fd_ >= 0;
}