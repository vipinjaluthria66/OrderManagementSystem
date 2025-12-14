//
// Created by Vipin Jaluthria on 14/07/25.
//



#ifndef FEED_HANDLER_H
#define FEED_HANDLER_H

#include <string>
#include <memory>
#include "Order.h"
#include "MPSCQueue.h"

class FeedHandler {
private:
    MPSCQueue<std::shared_ptr<Order>>& queue_;

public:
    FeedHandler(MPSCQueue<std::shared_ptr<Order>>& queue);
    void processFeedLine(const std::string& line, int producerId);
    void simulateFeedFromFile(const std::string& filename, int producerId);

    std::shared_ptr<Order> parseOrderLine(const std::string & line);

    void handleMessage(const std::string& line, int sourceId);
};

#endif
