#include <gtest/gtest.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/epoll.h>
#include "utils.h"

TEST(UtilsTest, SetNonBlocking) {
    // 创建一对 socket 用于测试
    int sv[2];
    ASSERT_EQ(socketpair(AF_UNIX, SOCK_STREAM, 0, sv), 0);

    // 默认是阻塞的
    int flags = fcntl(sv[0], F_GETFL);
    EXPECT_FALSE(flags & O_NONBLOCK);

    // 设置为非阻塞
    setNonBlocking(sv[0]);
    flags = fcntl(sv[0], F_GETFL);
    EXPECT_TRUE(flags & O_NONBLOCK);

    close(sv[0]);
    close(sv[1]);
}

TEST(UtilsTest, AddFdToEpoll) {
    int epollFd = epoll_create1(0);
    ASSERT_GT(epollFd, 0);

    // 创建 socketpair
    int sv[2];
    ASSERT_EQ(socketpair(AF_UNIX, SOCK_STREAM, 0, sv), 0);

    // 添加到 epoll
    addfd(epollFd, sv[0], true);

    // 验证：写入数据后能检测到事件
    write(sv[1], "test", 4);

    struct epoll_event events[1];
    int n = epoll_wait(epollFd, events, 1, 1000);
    EXPECT_EQ(n, 1);
    EXPECT_TRUE(events[0].events & EPOLLIN);

    close(sv[0]);
    close(sv[1]);
    close(epollFd);
}