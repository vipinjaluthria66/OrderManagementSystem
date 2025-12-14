//
// Created by Vipin Jaluthria on 14/07/25.
//

// Logger.cpp
#include "Logger.h"
#include <iostream>
#include <ctime>


#include "Logger.h"
#include <iostream>
#include <ctime>

Logger::Logger()
    : stopFlag_(false)
{
    logFile_.open("/app/logs/orderbook_log.txt", std::ios::app);
    consumerThread_ = std::thread(&Logger::processQueue, this);
}

Logger::~Logger() {
    stopFlag_ = true;
    logQueue_.push("EXIT"); // Signal to wake and exit

    if (consumerThread_.joinable()) {
        consumerThread_.join();
    }

    if (logFile_.is_open()) {
        logFile_.close();
    }
}

Logger& Logger::getInstance() {
    static Logger instance = Logger();
    return instance;
}

void Logger::push(const std::string& message) {
    logQueue_.push(message);
}


void Logger::processQueue() {
    while (true) {
        std::string msg;
        logQueue_.pop(msg);

        if (msg == "EXIT") {
            break;
        }

        // Add timestamp
        std::time_t now = std::time(nullptr);
        char buf[80];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&now));

        if (logFile_.is_open()) {
            logFile_ << "[" << buf << "] " << msg << std::endl;
        }
        std::cout << "[" << buf << "] " << msg << std::endl;
    }
}

