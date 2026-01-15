/*
 * Define individual limit order structure.  Orders are to be stored in FIFO for each price level.
 */

#pragma once

struct Order {
    int orderId;
    double price;
    double quantity;
    bool isBuy;
};

