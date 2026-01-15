/*
 * StrategyEngine interface for evaluating trading opportunities.
 */

#pragma once
#include <optional>
#include "OrderBook.h"
#include "Trade.h"

class StrategyEngine {
public:
    std::optional<Trade> evaluate(const OrderBook& book,
                                  const std::string& instrument);
};

