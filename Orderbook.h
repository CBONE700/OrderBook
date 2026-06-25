#pragma once

#include "Order.h"
#include "Trade.h"
#include "OrderModify.h"
#include "OrderBookLevelInfos.h"

#include <numeric>
#include <map>
#include <unordered_map>

class Orderbook
{
private:
    struct OrderEntry
    {
        OrderPointer order_{nullptr};
        OrderPointers::iterator location_;
    };

    std::map<Price, OrderPointers, std::greater<Price>> bids_;
    std::map<Price, OrderPointers, std::less<Price>> asks_;
    std::unordered_map<OrderId, OrderEntry> orders_;

    bool CanMatch(Side side, Price price) const;

    Trades MatchOrders();

public:
    Trades AddOrder(OrderPointer order);
    void CancelOrder(OrderId orderId);

    Trades ModifyOrder(OrderPointer order);

    std::size_t Size() const { return orders_.size(); }

    OrderbookLevelInfos GetOrderInfos() const;
};