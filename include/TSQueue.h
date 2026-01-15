/*
 * Initial version: Simple mutex queue between market datafeed producer and the consumer in the simulator.
 */

#pragma once
#include <queue>
#include <mutex>

template<typename T>
class TSQueue {
public:
    void push(const T& value) {
        std::lock_guard<std::mutex> lock(mtx_);
        q_.push(value);
    }

    bool pop(T& value) {
        std::lock_guard<std::mutex> lock(mtx_);
        if (q_.empty()) return false;
        value = q_.front();
        q_.pop();
        return true;
    }

private:
    std::queue<T> q_;
    std::mutex mtx_;
};

