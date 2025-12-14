//
// Created by Vipin Jaluthria on 14/07/25.
//

#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>

#include "MPSCQueue.h"

#pragma once
#include <thread>
#include <atomic>

class Logger {
public:
    static Logger& getInstance();
    void push(const std::string& message);
    ~Logger();

private:
    Logger();                            // Constructor (singleton)
    Logger(const Logger&) = delete;     // Disable copy
    Logger& operator=(const Logger&) = delete; // Disable assign

    void processQueue();                // Background thread function

    std::ofstream logFile_;
    MPSCQueue<std::string> logQueue_;  // Your custom queue
    std::thread consumerThread_;
    std::atomic<bool> stopFlag_;
};

#endif