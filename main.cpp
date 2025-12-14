#include <iostream>

#include "TcpServer.h"
#include "FeedHandler.h"
#include "OrderBook.h"
#include "Logger.h"
#include "MPSCQueue.h"

int main() {
    MPSCQueue<std::shared_ptr<Order>> orderQueue;
    OrderBook book;
    Logger &logger = Logger::getInstance();

    // Start single consumer thread
    std::thread consumerThread([&]() {
        while (true) {
            std::shared_ptr<Order> order;
            orderQueue.pop(order);
            if (!order) break; // nullptr as sentinel to stop

            book.addOrder(order);
            std::ostringstream oss;
            oss << "Consumer applied Order ID: " << order->getId();
            logger.push(oss.str());
        }
    });

    // Feed handler that will receive orders from TCP messages
    FeedHandler tcpFeedHandler(orderQueue);

    // TCP server
    TcpServer server(8080);
    server.setMessageHandler([&tcpFeedHandler](const std::string& msg) {
        tcpFeedHandler.handleMessage(msg, /*sourceId=*/99); // use 99 for TCP
    });

    // Start TCP server in a separate thread
    std::thread tcpThread([&]() {
        server.start();
    });

    // Start file-based producers as well
    // FeedHandler handler1(orderQueue);
    // FeedHandler handler2(orderQueue);
    //
    // std::thread producer1(&FeedHandler::simulateFeedFromFile, &handler1,
    //                       "/Users/vipinjaluthria/CLionProjects/OrderManagement/feed1.txt", 1);
    // std::thread producer2(&FeedHandler::simulateFeedFromFile, &handler2,
    //                       "/Users/vipinjaluthria/CLionProjects/OrderManagement/feed2.txt", 2);
    //
    // producer1.join();
    // producer2.join();

    // You can optionally wait for a signal to stop TCP (or press Enter)
    std::cout << "Press Enter to stop TCP server...\n";
    std::cin.get();

    server.stop();
    tcpThread.join();

    // Stop the consumer
    orderQueue.push(nullptr);
    consumerThread.join();

    std::cout << "All done!" << std::endl;
    std::ostringstream oss;
    oss << "All done!\n";
    logger.push(oss.str());
    logger.push("EXIT");

    return 0;
}


