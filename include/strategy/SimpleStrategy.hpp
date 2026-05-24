#pragma once

#include "Strategy.hpp"

namespace hft {

class SimpleStrategy : public Strategy {
public:
  SimpleStrategy(double spreadWidth = 0.5, Quantity orderSize = 100);
  ~SimpleStrategy() override = default;

  void onMarketData(Price bid, Price ask, Timestamp ts) override;
  void onTrade(const Trade& trade) override;

private:
  double spreadWidth;
  Quantity orderSize;
  Timestamp lastRebalance{0};
  void placeMarketMakingOrders(Price bid, Price ask, Timestamp ts);
  void rebalanceOrders(Timestamp ts);
};

} // namespace hft
