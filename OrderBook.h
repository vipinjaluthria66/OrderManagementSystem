//
// Created by Vipin Jaluthria on 14/07/25.
//

#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include <map>
#include <list>
#include <memory>
#include <string>
#include "Order.h"

class OrderBook {
public:
    // Add an order
    void addOrder(std::shared_ptr<Order> order);

    // Cancel order by ID
    void cancelOrder(uint64_t orderId);

    // Match orders (internal logic)
    void matchOrders();

    // Query best bid price
    double queryBestBid() const;

    // Query best ask price
    double queryBestAsk() const;

    // Print book snapshot as string
    std::string printBook() const;

private:
    // Price → list of orders at that price
    std::map<double, std::list<std::shared_ptr<Order>>, std::greater<>> bids_; // Descending price for bids
    std::map<double, std::list<std::shared_ptr<Order>>> asks_;                 // Ascending price for asks

    // Optional: map order ID to orders for fast lookup
    std::map<uint64_t, std::shared_ptr<Order>> allOrders_;
};

#endif //ORDERBOOK_H
