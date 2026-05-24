#pragma once

#include "core/Types.hpp"
#include "core/Order.hpp"
#include "core/Trade.hpp"
#include "orderbook/PriceLevel.hpp"
#include <map>
#include <queue>
#include <unordered_map>

namespace hft {

class OrderBook {
public:
  OrderBook() = default;
  ~OrderBook() = default;

  // Core operations
  OrderId addOrder(const Order& order);
  bool cancelOrder(OrderId id);
  bool modifyOrder(OrderId id, Quantity newQty, Price newPrice);

  // Query operations
  Price getBestBid() const;
  Price getBestAsk() const;
  std::vector<PriceLevel> getBookDepth(size_t levels = 5) const;

  // State inspection
  size_t getTotalOrders() const { return orderIndex.size(); }
  bool hasOrder(OrderId id) const { return orderIndex.find(id) != orderIndex.end(); }

private:
  // Order storage: price -> queue of orders (FIFO at same price)
  std::map<Price, std::queue<Order>, std::greater<Price>> bids;   // Descending
  std::map<Price, std::queue<Order>> asks;                          // Ascending

  // Fast lookup by OrderId
  std::unordered_map<OrderId, Order> orderIndex;

  // Helper to track which side and price level an order belongs to
  struct OrderLocation {
    bool isBid;
    Price price;
  };
  std::unordered_map<OrderId, OrderLocation> orderLocations;
};

} // namespace hft
