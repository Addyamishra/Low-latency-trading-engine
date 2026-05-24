#include "strategy/SimpleStrategy.hpp"

namespace hft {

SimpleStrategy::SimpleStrategy(double spread, Quantity size)
  : Strategy("SimpleMarketMaker"), spreadWidth(spread), orderSize(size) {}

void SimpleStrategy::onMarketData(Price bid, Price ask, Timestamp ts) {
  placeMarketMakingOrders(bid, ask, ts);
  rebalanceOrders(ts);
}

void SimpleStrategy::onTrade(const Trade& trade) {
  // Update position based on trade
  if (trade.buyOrderId != 0) {
    position += trade.qty;
    pnl += trade.qty * trade.price;
  }
  if (trade.sellOrderId != 0) {
    position -= trade.qty;
    pnl -= trade.qty * trade.price;
  }
}

void SimpleStrategy::placeMarketMakingOrders(Price bid, Price ask, Timestamp ts) {
  // Place a bid and an ask around the spread
  // submitOrder(Side::BUY, bid - spreadWidth, orderSize, ts);
  // submitOrder(Side::SELL, ask + spreadWidth, orderSize, ts);
}

void SimpleStrategy::rebalanceOrders(Timestamp ts) {
  // Periodically rebalance orders
  if (position > 0) {
    // Reduce long position bias
  } else if (position < 0) {
    // Reduce short position bias
  }
}

} // namespace hft
