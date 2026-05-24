#pragma once

#include "core/Types.hpp"
#include "core/Order.hpp"
#include "core/Trade.hpp"
#include "orderbook/OrderBook.hpp"
#include <vector>
#include <functional>

namespace hft {

class MatchingEngine {
public:
  MatchingEngine(OrderBook* orderBook);
  ~MatchingEngine() = default;

  // Process an incoming order and return matched trades
  std::vector<Trade> submitOrder(const Order& order);

  // Query
  const std::vector<Trade>& getTradeLog() const { return trades; }
  size_t getTotalTradeCount() const { return trades.size(); }

  // Callbacks
  using TradeCallback = std::function<void(const Trade&)>;
  void registerTradeCallback(TradeCallback cb) { tradeCallbacks.push_back(cb); }

private:
  OrderBook* orderBook;
  std::vector<Trade> trades;
  TradeId nextTradeId{1};
  std::vector<TradeCallback> tradeCallbacks;

  // Matching logic
  std::vector<Trade> matchOrder(const Order& incomingOrder);
  void executeTrade(const Order& buyOrder, const Order& sellOrder, Quantity qty);
  void notifyTradeCallbacks(const Trade& trade);
};

} // namespace hft
