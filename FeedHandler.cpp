//
// Created by Vipin Jaluthria on 14/07/25.
//


#include "FeedHandler.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <memory>

#include "Logger.h"

FeedHandler::FeedHandler(MPSCQueue<std::shared_ptr<Order> > &queue)
    : queue_(queue) {
}

void FeedHandler::processFeedLine(const std::string &line, int producerId) {
    std::istringstream ss(line);
    std::string token;
    std::getline(ss, token, ',');

    if (token == "ADD") {
        int id;
        std::string sideStr;
        uint32_t qty;
        double price;

        std::getline(ss, token, ',');
        id = std::stoi(token);
        std::getline(ss, token, ',');
        sideStr = token;
        std::getline(ss, token, ',');
        qty = std::stoul(token);
        std::getline(ss, token, ',');
        price = std::stod(token);

        OrderSide side = (sideStr == "BUY") ? OrderSide::BUY : OrderSide::SELL;
        auto order = std::make_shared<Order>(id, price, qty, side, OrderType::LIMIT);

        queue_.push(order);
        std::cout << "Producer" << producerId << " pushed Order ID: " << id << std::endl;
        std::ostringstream oss;
        oss << "Producer" << producerId << "pushed Order ID: " << id << "\n";
        Logger::getInstance().push(oss.str());
    } else {
        std::cout << "Unknown feed command: " << token << std::endl;
    }
}

void FeedHandler::simulateFeedFromFile(const std::string &filename, int producerId) {
    std::ifstream file(filename);
    std::string line;
    while (std::getline(file, line)) {
        processFeedLine(line, producerId);
    }
    std::cout << "Producer " << producerId << " finished." << std::endl;
    std::ostringstream oss;
    oss << "Producer " << producerId << " finished." << std::endl;
    Logger::getInstance().push(oss.str());
}

std::string trim(const std::string& s) {
    auto start = s.find_first_not_of(" \n\r\t");
    auto end = s.find_last_not_of(" \n\r\t");
    return (start == std::string::npos) ? "" : s.substr(start, end - start + 1);
}


void FeedHandler::handleMessage(const std::string& line, const int sourceId) {
    std::cout << "tcp  " << sourceId << "msg" << line << std::endl;
    std::ostringstream oss;
    oss << "tcp  " << sourceId << " msg" << line << std::endl;
    Logger::getInstance().push(oss.str());
    auto cleanLine = trim(line);
    auto order = parseOrderLine(cleanLine);
    if (order) {
        queue_.push(order);
    }
}


std::shared_ptr<Order> FeedHandler::parseOrderLine(const std::string &line) {
    std::istringstream iss(line);
    std::string typeStr, idStr, priceStr, qtyStr, sideStr, orderTypeStr;

    std::getline(iss, typeStr, ',');
    std::getline(iss, idStr, ',');
    std::getline(iss, priceStr, ',');
    std::getline(iss, qtyStr, ',');
    std::getline(iss, sideStr, ',');
    std::getline(iss, orderTypeStr, ',');

    if (typeStr != "ADD") {
        std::cerr << "Unsupported message type: " << typeStr << "\n";
        return nullptr;
    }

    uint64_t id = std::stoull(idStr);
    double price = std::stod(priceStr);
    uint32_t quantity = std::stoul(qtyStr);

    OrderSide side;
    if (sideStr == "BUY") side = OrderSide::BUY;
    else if (sideStr == "SELL") side = OrderSide::SELL;
    else {
        std::cerr << "Invalid order side: " << sideStr << "\n";
        return nullptr;
    }

    OrderType type;
    if (orderTypeStr == "LIMIT") type = OrderType::LIMIT;
    else if (orderTypeStr == "MARKET") type = OrderType::MARKET;
    else {
        std::cerr << "Invalid order type: " << orderTypeStr << "\n";
        return nullptr;
    }
    std::ostringstream oss;
    oss << "Order ID: " << id << "\n";
    Logger::getInstance().push(oss.str());
    return std::make_shared<Order>(id, price, quantity, side, type);
}