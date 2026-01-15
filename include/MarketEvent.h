/*
 * Define MarketEvent structure which represents single data feed from exchange.
 */

#pragma once
#include <string>
#include <cstdint>

struct MarketEvent {
    int eventId;
    std::string instrument;
    double price;
    double quantity;
    bool isBuy;
    uint64_t timestamp_ns;
};

