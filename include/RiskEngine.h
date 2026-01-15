/*
 * Interface for enforcing position based risk constraints.
 */

#pragma once
#include "Trade.h"
#include <unordered_map>

class RiskEngine {
public:
    bool canTrade(const Trade& t);
    void updatePosition(const Trade& t);

private:
    std::unordered_map<std::string, double> position_;
    const double maxPos_ = 100.0;
};

