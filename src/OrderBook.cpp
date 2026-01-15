/*
 * Implement core orderbook logic:
 * Process incoming market events data.
 * Maintain price FIFO queues for bid/ask prices.
 * Simulate trade execution.
 */

#include "OrderBook.h"
#include <algorithm>

void OrderBook::processEvent(const MarketEvent& ev) {
    std::lock_guard<std::mutex> lock(mtx_);
    Order o{ev.eventId, ev.price, ev.quantity, ev.isBuy};
    if (o.isBuy) bids_[o.price].push_back(o);
    else asks_[o.price].push_back(o);
}

void OrderBook::simulateTrade(const Trade& t) {
    std::lock_guard<std::mutex> lock(mtx_);
    double qty = t.quantity;

    if (t.isBuy) {
        for (auto it = asks_.begin(); it != asks_.end() && qty > 0;) {
            auto& q = it->second;
            while (!q.empty() && qty > 0) {
                double fill = std::min(q.front().quantity, qty);
                q.front().quantity -= fill;
                qty -= fill;
                if (q.front().quantity == 0) q.pop_front();
            }
            if (q.empty()) it = asks_.erase(it);
            else ++it;
        }
    }
}

double OrderBook::bestBid() const {
    std::lock_guard<std::mutex> lock(mtx_);
    return bids_.empty() ? 0.0 : bids_.begin()->first;
}

double OrderBook::bestAsk() const {
    std::lock_guard<std::mutex> lock(mtx_);
    return asks_.empty() ? 0.0 : asks_.begin()->first;
}

