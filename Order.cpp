//
// Created by Vipin Jaluthria on 14/07/25.
//

#include "Order.h"

// Constructor
Order::Order(uint64_t id,
             double price,
             uint32_t quantity,
             OrderSide side,
             OrderType type)
    : id_(id),
      price_(price),
      quantity_(quantity),
      remaining_quantity_(quantity),
      side_(side),
      type_(type),
      status_(OrderStatus::NEW),
      timestamp_(std::chrono::high_resolution_clock::now())
{
}

// Getters
uint64_t Order::getId() const {
    return id_;
}

double Order::getPrice() const {
    return price_;
}

uint32_t Order::getQuantity() const {
    return quantity_;
}

uint32_t Order::getRemainingQuantity() const {
    return remaining_quantity_;
}

OrderSide Order::getSide() const {
    return side_;
}

OrderType Order::getType() const {
    return type_;
}

OrderStatus Order::getStatus() const {
    return status_;
}

std::chrono::time_point<std::chrono::high_resolution_clock> Order::getTimestamp() const {
    return timestamp_;
}

// Setters / Modifiers
void Order::setStatus(OrderStatus status) {
    status_ = status;
}

void Order::reduceQuantity(uint32_t qty) {
    if (qty >= remaining_quantity_) {
        remaining_quantity_ = 0;
        status_ = OrderStatus::FILLED;
    } else {
        remaining_quantity_ -= qty;
        status_ = OrderStatus::PARTIALLY_FILLED;
    }
}

