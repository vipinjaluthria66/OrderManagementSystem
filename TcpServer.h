//
// Created by Vipin Jaluthria on 19/07/25.
//

#ifndef TCPSERVER_H
#define TCPSERVER_H

#pragma once

#include <functional>
#include <string>

class TcpServer {
public:
    explicit TcpServer(int port);
    ~TcpServer();

    void start();
    void stop();

    void setMessageHandler(std::function<void(const std::string &)> handler);

private:
    int port_;
    int server_fd_;
    int epoll_fd_;
    bool isRunning_;
    std::function<void(const std::string &)> messageHandler_;

    void handleClient(int client_fd);
};

#endif //TCPSERVER_H
