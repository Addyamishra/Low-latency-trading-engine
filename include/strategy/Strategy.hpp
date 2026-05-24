#pragma once

#include "core/Types.hpp"
#include "core/Trade.hpp"
#include "orderbook/OrderBook.hpp"
#include "matching/MatchingEngine.hpp"

namespace hft {

class Strategy {
public:
  explicit Strategy(const std::string& name) : strategyName(name) {}
  virtual ~Strategy() = default;

  // Called when market data is updated
  virtual void onMarketData(Price bid, Price ask, Timestamp ts) = 0;

  // Called when a trade is executed for an order this strategy placed
  virtual void onTrade(const Trade& trade) = 0;

  // Order placement
  OrderId submitOrder(Side side, Price price, Quantity qty, Timestamp ts);
  bool cancelOrder(OrderId id);

  // State inspection
  const std::string& getName() const { return strategyName; }
  int64_t getPosition() const { return position; }
  double getPnL() const { return pnl; }

protected:
  std::string strategyName;
  OrderBook* orderBook{nullptr};
  MatchingEngine* matchingEngine{nullptr};
  int64_t position{0};
  double pnl{0.0};
  std::vector<OrderId> activeOrders;
};

} // namespace hft
