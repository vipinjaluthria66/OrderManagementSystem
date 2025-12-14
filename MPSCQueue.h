//
// Created by Vipin Jaluthria on 15/07/25.
//




#ifndef MPSC_QUEUE_H
#define MPSC_QUEUE_H

#include <queue>
#include <mutex>
#include <condition_variable>

template <typename T>
class MPSCQueue {
private:
    std::queue<T> queue_;
    std::mutex mtx_;
    std::condition_variable cv_;

public:
    void push(const T& item) {
        {
            std::lock_guard<std::mutex> lock(mtx_);
            queue_.push(item);
        }
        cv_.notify_one();
    }

    bool pop(T &item) {
        std::unique_lock<std::mutex> lock(mtx_);
        cv_.wait(lock, [this] { return !queue_.empty(); });

        if (!queue_.empty()) {
            item = queue_.front();
            // std::cout <<"item::"<<item;
            queue_.pop();
            return true;
        }
        return false;
    }

    bool empty() {
        std::lock_guard<std::mutex> lock(mtx_);
        return queue_.empty();
    }
};

#endif
