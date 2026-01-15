/*
 * Impleent basic spread based strategy to generate trades.
 */

#include "StrategyEngine.h"

std::optional<Trade> StrategyEngine::evaluate(const OrderBook& book,
                                              const std::string& inst) {
    double bid = book.bestBid();
    double ask = book.bestAsk();
    if (bid > 0 && ask > bid + 0.05) {
        return Trade{inst, ask, 1.0, true};
    }
    return std::nullopt;
}

