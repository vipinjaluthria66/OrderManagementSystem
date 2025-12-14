//
// Created by Vipin Jaluthria on 14/07/25.
//

#ifndef ORDER_H
#define ORDER_H

#pragma once

#include <string>
#include <cstdint>
#include <chrono>

enum class OrderSide {
    BUY,
    SELL
};

enum class OrderType {
    LIMIT,
    MARKET
};

enum class OrderStatus {
    NEW,
    PARTIALLY_FILLED,
    FILLED,
    CANCELLED
};

class Order {
public:
    // Constructors
    Order(uint64_t id,
          double price,
          uint32_t quantity,
          OrderSide side,
          OrderType type);

    // Getters
    uint64_t getId() const;
    double getPrice() const;
    uint32_t getQuantity() const;
    OrderSide getSide() const;
    OrderType getType() const;
    OrderStatus getStatus() const;
    uint32_t getRemainingQuantity() const;
    std::chrono::time_point<std::chrono::high_resolution_clock> getTimestamp() const;

    // Setters / Modifiers
    void setStatus(OrderStatus status);
    void reduceQuantity(uint32_t qty);

private:
    uint64_t id_;
    double price_;
    uint32_t quantity_;
    uint32_t remaining_quantity_;
    OrderSide side_;
    OrderType type_;
    OrderStatus status_;
    std::chrono::time_point<std::chrono::high_resolution_clock> timestamp_;
};


#endif //ORDER_H
