//
// Created by Vipin Jaluthria on 14/07/25.
//


#include "OrderBook.h"
#include "Logger.h"
#include <iostream>
#include <sstream> // For building string output

// Add an order to the book
void OrderBook::addOrder(std::shared_ptr<Order> order) {
    // Add to ID map
    allOrders_[order->getId()] = order;

    // Add to bids or asks
    if (order->getSide() == OrderSide::BUY) {
        bids_[order->getPrice()].push_back(order);
    } else {
        asks_[order->getPrice()].push_back(order);
    }
    Logger::getInstance().push("Added order ID: " + std::to_string(order->getId()) + ", Side: " + (order->getSide() == OrderSide::BUY ? "BUY" : "SELL") + ", Qty: " + std::to_string(order->getQuantity()) + ", Price: " + std::to_string(order->getPrice()));

    // After adding, try to match
    matchOrders();
}

// Cancel an existing order
void OrderBook::cancelOrder(uint64_t orderId) {
    auto it = allOrders_.find(orderId);
    if (it == allOrders_.end()) {
        std::cout << "Order ID " << orderId << " not found!\n";
        return;
    }

    std::shared_ptr<Order> order = it->second;

    if (order->getSide() == OrderSide::BUY) {
        auto priceLevelIt = bids_.find(order->getPrice());
        if (priceLevelIt != bids_.end()) {
            priceLevelIt->second.remove(order);
            if (priceLevelIt->second.empty()) {
                bids_.erase(priceLevelIt);
            }
        }
    } else {
        auto priceLevelIt = asks_.find(order->getPrice());
        if (priceLevelIt != asks_.end()) {
            priceLevelIt->second.remove(order);
            if (priceLevelIt->second.empty()) {
                asks_.erase(priceLevelIt);
            }
        }
    }

    order->setStatus(OrderStatus::CANCELLED);
    allOrders_.erase(it);
}

// Core matching logic
void OrderBook::matchOrders() {
    while (!bids_.empty() && !asks_.empty()) {
        auto bestBidIt = bids_.begin();
        auto bestAskIt = asks_.begin();

        double bestBidPrice = bestBidIt->first;
        double bestAskPrice = bestAskIt->first;

        // Check if crossed
        if (bestBidPrice >= bestAskPrice) {
            auto &bidOrders = bestBidIt->second;
            auto &askOrders = bestAskIt->second;

            auto buyOrder = bidOrders.front();
            auto sellOrder = askOrders.front();

            uint32_t tradeQty = std::min(buyOrder->getRemainingQuantity(), sellOrder->getRemainingQuantity());

            buyOrder->reduceQuantity(tradeQty);
            sellOrder->reduceQuantity(tradeQty);

            std::cout << "Matched Trade! Price: " << bestAskPrice << ", Quantity: " << tradeQty << "\n";
            Logger::getInstance().push("Matched trade! Price: " + std::to_string(bestAskPrice) + ", Quantity: " + std::to_string(tradeQty));
            if (buyOrder->getRemainingQuantity() == 0) {
                bidOrders.pop_front();
                allOrders_.erase(buyOrder->getId());
            }
            if (sellOrder->getRemainingQuantity() == 0) {
                askOrders.pop_front();
                allOrders_.erase(sellOrder->getId());
            }

            // Clean empty price levels
            if (bidOrders.empty()) {
                bids_.erase(bestBidIt);
            }
            if (askOrders.empty()) {
                asks_.erase(bestAskIt);
            }
        } else {
            // No more matches possible
            break;
        }
    }
}

// Get best bid price
double OrderBook::queryBestBid() const {
    if (!bids_.empty()) {
        return bids_.begin()->first;
    }
    return 0.0; // No bids
}

// Get best ask price
double OrderBook::queryBestAsk() const {
    if (!asks_.empty()) {
        return asks_.begin()->first;
    }
    return 0.0; // No asks
}

// Print book snapshot as string
std::string OrderBook::printBook() const {
    std::ostringstream oss;
    oss << "----- Order Book Snapshot -----\n";
    oss << "Asks (Sell):\n";
    for (const auto &askLevel : asks_) {
        oss << "  Price: " << askLevel.first << " -> Orders: " << askLevel.second.size() << "\n";
    }
    oss << "Bids (Buy):\n";
    for (const auto &bidLevel : bids_) {
        oss << "  Price: " << bidLevel.first << " -> Orders: " << bidLevel.second.size() << "\n";
    }
    oss << "-------------------------------\n";
    return oss.str();
}