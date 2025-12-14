cmake_minimum_required(VERSION 3.25.1)
project(OrderManagement)

set(CMAKE_CXX_STANDARD 20)

add_executable(OrderManagement main.cpp
        Order.cpp
        Order.h
        OrderBook.h
        OrderBook.cpp
        Logger.h
        Logger.cpp
        FeedHandler.h
        FeedHandler.cpp
        ThreadPool.h
        ThreadPool.cpp
        MPSCQueue.h
        TcpServer.cpp
        TcpServer.h)
