//
// Created by Logan Kline on 10/21/26.
//
#include "SocketHandle.hpp"
#include <gtest/gtest.h>
#include <sys/fcntl.h>
#include <sys/socket.h>


TEST(SocketHandleTest, DefaultConstruction) {
    SocketHandle socketHandle;

    EXPECT_EQ(socketHandle.IsValid(), false);
    EXPECT_EQ(socketHandle.Get(), -1);
}

TEST(SocketHandleTest, MoveConstruction) {

    int fd = socket(AF_INET, SOCK_STREAM, 0);

    ASSERT_NE(fd, -1);

    SocketHandle socketHandle1(fd);
    SocketHandle socketHandle2(std::move(socketHandle1));

    EXPECT_EQ(socketHandle1.IsValid(), false);
    EXPECT_EQ(socketHandle1.Get(), -1);
    EXPECT_EQ(socketHandle2.IsValid(), true);
    EXPECT_EQ(socketHandle2.Get(), fd);

}

TEST(SocketHandleTest, MoveAssignment) {
    int fd1 = socket(AF_INET, SOCK_STREAM, 0);
    int fd2 = socket(AF_INET, SOCK_STREAM, 0);

    ASSERT_NE(fd1, -1);
    ASSERT_NE(fd2, -1);

    SocketHandle socketHandle1(fd1);
    SocketHandle socketHandle2(fd2);
    socketHandle2 = std::move(socketHandle1);

    EXPECT_EQ(socketHandle1.IsValid(), false);
    EXPECT_EQ(socketHandle1.Get(), -1);
    EXPECT_EQ(socketHandle2.IsValid(), true);
    EXPECT_EQ(socketHandle2.Get(), fd1);
    EXPECT_EQ(fcntl(fd2, F_GETFD), -1);
    EXPECT_EQ(errno, EBADF);
}

TEST(SocketHandleTest, DestructorCleanup) {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    ASSERT_NE(fd, -1);

    {
        SocketHandle socketHandle(fd);
        EXPECT_TRUE(socketHandle.IsValid());
        EXPECT_NE(fcntl(fd, F_GETFD), -1);
    }

    EXPECT_EQ(fcntl(fd, F_GETFD), -1);
    EXPECT_EQ(errno, EBADF);
}