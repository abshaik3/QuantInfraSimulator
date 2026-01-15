/*
 * Create in memory level-2 orderbook from the incoming market data by using per price FIFO queues.
 */

#pragma once
#include <map>
#include <deque>
#include <mutex>
#include "MarketEvent.h"
#include "Order.h"
#include "Trade.h"

class OrderBook {
public:
    void processEvent(const MarketEvent& ev);
    void simulateTrade(const Trade& trade);
    double bestBid() const;
    double bestAsk() const;

private:
    std::map<double, std::deque<Order>, std::greater<double>> bids_;
    std::map<double, std::deque<Order>> asks_;
    mutable std::mutex mtx_;
};

