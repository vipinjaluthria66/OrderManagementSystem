#include "TcpServer.h"
#include "Logger.h"

#include <iostream>
#include <sstream>
#include <unistd.h>
#include <cstring>
#include <sys/epoll.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <stdexcept>
#include <string>

constexpr int MAX_EVENTS = 10;
constexpr int BUFFER_SIZE = 1024;

TcpServer::TcpServer(int port)
    : port_(port), server_fd_(-1), epoll_fd_(-1), isRunning_(false) {}

TcpServer::~TcpServer() {
    stop();
}

void TcpServer::start() {
    server_fd_ = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK, 0);
    if (server_fd_ < 0)
        throw std::runtime_error("Socket creation failed");

    int opt = 1;
    setsockopt(server_fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port_);

    if (bind(server_fd_, (sockaddr*)&server_addr, sizeof(server_addr)) < 0)
        throw std::runtime_error("Bind failed");

    if (listen(server_fd_, SOMAXCONN) < 0)
        throw std::runtime_error("Listen failed");

    epoll_fd_ = epoll_create1(0);
    if (epoll_fd_ < 0)
        throw std::runtime_error("epoll_create1 failed");

    epoll_event ev{};
    ev.events = EPOLLIN;
    ev.data.fd = server_fd_;
    if (epoll_ctl(epoll_fd_, EPOLL_CTL_ADD, server_fd_, &ev) < 0)
        throw std::runtime_error("epoll_ctl add server_fd failed");

    isRunning_ = true;

    Logger::getInstance().push("TCP Server started on port " + std::to_string(port_));

    epoll_event events[MAX_EVENTS];

    while (isRunning_) {
        int n = epoll_wait(epoll_fd_, events, MAX_EVENTS, -1);
        if (n < 0) {
            if (errno == EINTR) continue;
            throw std::runtime_error("epoll_wait failed");
        }

        for (int i = 0; i < n; ++i) {
            if (events[i].data.fd == server_fd_) {
                sockaddr_in client_addr{};
                socklen_t client_len = sizeof(client_addr);
                int client_fd = accept4(server_fd_, (sockaddr*)&client_addr, &client_len, SOCK_NONBLOCK);
                if (client_fd >= 0) {
                    Logger::getInstance().push("Client connected: FD " + std::to_string(client_fd));

                    epoll_event client_ev{};
                    client_ev.events = EPOLLIN | EPOLLET | EPOLLRDHUP;
                    client_ev.data.fd = client_fd;
                    if (epoll_ctl(epoll_fd_, EPOLL_CTL_ADD, client_fd, &client_ev) < 0) {
                        close(client_fd);
                    }
                }
            } else {
                handleClient(events[i].data.fd);
            }
        }
    }
}

void TcpServer::handleClient(const int client_fd) {
    char buffer[BUFFER_SIZE];

    while (true) {
        ssize_t bytes_received = recv(client_fd, buffer, sizeof(buffer) - 1, 0);

        if (bytes_received == 0) {
            Logger::getInstance().push("Client disconnected (EOF): FD " + std::to_string(client_fd));
            epoll_ctl(epoll_fd_, EPOLL_CTL_DEL, client_fd, nullptr);
            close(client_fd);
            break;
        } else if (bytes_received < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                break;  // No more data
            } else {
                Logger::getInstance().push("Recv error on FD " + std::to_string(client_fd) +
                                           " (errno=" + std::to_string(errno) + ")");
                epoll_ctl(epoll_fd_, EPOLL_CTL_DEL, client_fd, nullptr);
                close(client_fd);
                break;
            }
        }

        buffer[bytes_received] = '\0';
        std::string message(buffer);

        Logger::getInstance().push("Received from FD " + std::to_string(client_fd) + ": " + message);

        if (messageHandler_) {
            messageHandler_(message);
        }

        send(client_fd, buffer, bytes_received, 0);
    }
}

void TcpServer::stop() {
    isRunning_ = false;

    if (epoll_fd_ >= 0) {
        close(epoll_fd_);
        epoll_fd_ = -1;
    }

    if (server_fd_ >= 0) {
        close(server_fd_);
        server_fd_ = -1;
    }
}

void TcpServer::setMessageHandler(std::function<void(const std::string&)> handler) {
    messageHandler_ = std::move(handler);
}