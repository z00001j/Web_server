#include "server.h"
#include "utils.h"
#include "http_request.h"
#include "http_response.h"
#include "router.h"

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/epoll.h>
#include <unistd.h>
#include <cstring>
#include <cstdio>
#include <cerrno>

#define MAX_EVENTS 10000
#define BUFFER_SIZE 4096

WebServer::WebServer(int port)
    : port_(port), listenFd_(-1), epollFd_(-1) {}

WebServer::~WebServer() {
    if (listenFd_ != -1) close(listenFd_);
    if (epollFd_ != -1) close(epollFd_);
}

void WebServer::initSocket() {
    listenFd_ = socket(AF_INET, SOCK_STREAM, 0);
    if (listenFd_ < 0) {
        perror("socket error");
        exit(EXIT_FAILURE);
    }

    int opt = 1;
    setsockopt(listenFd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port_);

    if (bind(listenFd_, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind error");
        exit(EXIT_FAILURE);
    }

    if (listen(listenFd_, 5) < 0) {
        perror("listen error");
        exit(EXIT_FAILURE);
    }

    printf("🚀 Web服务器启动成功！\n");
    printf("📡 监听端口: %d\n", port_);
    printf("🌐 访问: http://localhost:%d/\n\n", port_);

    epollFd_ = epoll_create1(0);
    if (epollFd_ < 0) {
        perror("epoll_create1 error");
        exit(EXIT_FAILURE);
    }

    addfd(epollFd_, listenFd_, false);
}

void WebServer::handleNewConnection() {
    struct sockaddr_in clientAddr{};
    socklen_t clientAddrLen = sizeof(clientAddr);

    while (true) {
        int clientFd = accept(listenFd_, (struct sockaddr*)&clientAddr, &clientAddrLen);

        if (clientFd < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) break;
            perror("accept error");
            break;
        }

        char clientIp[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &clientAddr.sin_addr, clientIp, sizeof(clientIp));
        printf("✅ 新连接: %s:%d\n", clientIp, ntohs(clientAddr.sin_port));

        addfd(epollFd_, clientFd, true);
    }
}

void WebServer::handleClient(int clientFd) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));
    std::string requestData;

    while (true) {
        int bytesRead = recv(clientFd, buffer, sizeof(buffer) - 1, 0);

        if (bytesRead < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) break;
            close(clientFd);
            return;
        } else if (bytesRead == 0) {
            close(clientFd);
            return;
        }

        buffer[bytesRead] = '\0';
        requestData += buffer;

        if (requestData.find("\r\n\r\n") != std::string::npos) break;
    }

    if (requestData.empty()) {
        close(clientFd);
        return;
    }

    HttpRequest req;
    if (!parseRequest(requestData, req)) {
        std::string response = HttpResponseBuilder::badRequest();
        send(clientFd, response.c_str(), response.size(), 0);
        close(clientFd);
        return;
    }

    printf("[%s] %s\n", req.method.c_str(), req.path.c_str());

    std::string response = Router::route(req);
    send(clientFd, response.c_str(), response.size(), 0);

    if (req.headers.count("Connection") && req.headers["Connection"] == "close") {
        close(clientFd);
    }
}

void WebServer::eventLoop() {
    struct epoll_event events[MAX_EVENTS];

    while (true) {
        int nfds = epoll_wait(epollFd_, events, MAX_EVENTS, -1);

        if (nfds < 0) {
            if (errno == EINTR) continue;
            perror("epoll_wait error");
            break;
        }

        for (int i = 0; i < nfds; i++) {
            int fd = events[i].data.fd;

            if (fd == listenFd_) {
                handleNewConnection();
            } else if (events[i].events & EPOLLIN) {
                handleClient(fd);
            } else if (events[i].events & (EPOLLHUP | EPOLLERR)) {
                printf("❌ 连接关闭: fd=%d\n", fd);
                epoll_ctl(epollFd_, EPOLL_CTL_DEL, fd, nullptr);
                close(fd);
            }
        }
    }
}

void WebServer::start() {
    initSocket();
    eventLoop();
}