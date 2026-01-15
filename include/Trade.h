/*
 * Defines trade structure representing order execution by simulator.
 */

#pragma once
#include <string>

struct Trade {
    std::string instrument;
    double price;
    double quantity;
    bool isBuy;
};

