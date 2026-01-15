/*
 * Implement position based risk checks.
 */

#include "RiskEngine.h"

bool RiskEngine::canTrade(const Trade& t) {
    return std::abs(position_[t.instrument] +
                    (t.isBuy ? t.quantity : -t.quantity)) <= maxPos_;
}

void RiskEngine::updatePosition(const Trade& t) {
    position_[t.instrument] += (t.isBuy ? t.quantity : -t.quantity);
}

