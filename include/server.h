#ifndef SERVER_H
#define SERVER_H

class WebServer {
public:
    explicit WebServer(int port = 8080);
    ~WebServer();

    void start();

private:
    int port_;
    int listenFd_;
    int epollFd_;

    void initSocket();
    void eventLoop();
    void handleNewConnection();
    void handleClient(int clientFd);
};

#endif