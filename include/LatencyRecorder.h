/*
 * Used for checking end to end latency.
 */

#pragma once
#include <vector>
#include <mutex>
#include <algorithm>
#include <iostream>

class LatencyRecorder {
public:
    void record(uint64_t ns) {
        std::lock_guard<std::mutex> lock(mtx_);
        latencies_.push_back(ns);
    }

    void report() {
        if (latencies_.empty()) return;
        std::sort(latencies_.begin(), latencies_.end());
        auto p50 = latencies_[latencies_.size() * 0.5];
        auto p99 = latencies_[latencies_.size() * 0.99];

        std::cout << "\nLatency (ns)\n"
                  << "Samples: " << latencies_.size() << "\n"
                  << "p50: " << p50 << "\n"
                  << "p99: " << p99 << "\n";
    }

private:
    std::vector<uint64_t> latencies_;
    std::mutex mtx_;
};

