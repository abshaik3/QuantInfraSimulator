/*
 * main
 */

#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>
#include "TSQueue.h"
#include "MarketEvent.h"
#include "OrderBook.h"
#include "StrategyEngine.h"
#include "RiskEngine.h"
#include "LatencyRecorder.h"

uint64_t nowNs() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}

int main() {
    TSQueue<MarketEvent> q;
    OrderBook book;
    StrategyEngine strat;
    RiskEngine risk;
    LatencyRecorder latency;
    std::atomic<bool> running{true};

    std::thread producer([&] {
        int id = 0;
        while (running) {
            MarketEvent ev{id++, "AAPL", 265.0, 1.0, id % 2, nowNs()};
            q.push(ev);
        }
    });

    std::thread consumer([&] {
        while (running) {
            MarketEvent ev;
            if (q.pop(ev)) {
                book.processEvent(ev);
                auto t = strat.evaluate(book, "AAPL");
                if (t && risk.canTrade(*t)) {
                    risk.updatePosition(*t);
                    book.simulateTrade(*t);
                }
                latency.record(nowNs() - ev.timestamp_ns);
            }
        }
    });

    std::this_thread::sleep_for(std::chrono::seconds(5));
    running = false;

    producer.join();
    consumer.join();
    latency.report();
}

