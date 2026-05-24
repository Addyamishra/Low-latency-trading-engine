#include "pnl/PnLTracker.hpp"

namespace hft {

void Position::updateFromTrade(const Trade& trade, bool isBuyer) {
  Quantity tradeQty = isBuyer ? trade.qty : -trade.qty;
  
  if ((quantity > 0 && tradeQty > 0) || (quantity < 0 && tradeQty < 0)) {
    // Increasing position
    double totalCost = avgCost * std::abs(quantity) + trade.price * std::abs(tradeQty);
    quantity += tradeQty;
    avgCost = totalCost / std::abs(quantity);
  } else if (quantity != 0 && ((quantity > 0 && tradeQty < 0) || (quantity < 0 && tradeQty > 0))) {
    // Reducing or reversing position
    if (std::abs(quantity) >= std::abs(tradeQty)) {
      // Closing position
      double pnlFromTrade = (trade.price - avgCost) * std::abs(tradeQty);
      if (quantity < 0) pnlFromTrade = -pnlFromTrade;
      realizedPnL += pnlFromTrade;
      quantity += tradeQty;
    } else {
      // Reversing position
      double pnlFromTrade = (trade.price - avgCost) * std::abs(quantity);
      if (quantity < 0) pnlFromTrade = -pnlFromTrade;
      realizedPnL += pnlFromTrade;
      quantity += tradeQty;
      avgCost = trade.price;
    }
  } else {
    // Opening position
    quantity = tradeQty;
    avgCost = trade.price;
  }

  trades.push_back(trade);
}

void PnLTracker::onTrade(const Trade& trade, const std::string& symbol, bool isBuyer) {
  if (positions.find(symbol) == positions.end()) {
    positions[symbol] = Position(symbol);
  }
  positions[symbol].updateFromTrade(trade, isBuyer);
}

void PnLTracker::updateMarketPrice(const std::string& symbol, Price price) {
  marketPrices[symbol] = price;
  if (positions.find(symbol) != positions.end()) {
    auto& pos = positions[symbol];
    if (pos.quantity != 0) {
      pos.unrealizedPnL = (price - pos.avgCost) * pos.quantity;
    }
  }
}

Position PnLTracker::getPosition(const std::string& symbol) const {
  auto it = positions.find(symbol);
  if (it != positions.end()) {
    return it->second;
  }
  return Position(symbol);
}

double PnLTracker::getRealizedPnL() const {
  double total = 0.0;
  for (const auto& [symbol, pos] : positions) {
    total += pos.realizedPnL;
  }
  return total;
}

double PnLTracker::getUnrealizedPnL() const {
  double total = 0.0;
  for (const auto& [symbol, pos] : positions) {
    total += pos.unrealizedPnL;
  }
  return total;
}

double PnLTracker::getTotalPnL() const {
  return getRealizedPnL() + getUnrealizedPnL();
}

void PnLTracker::exportToCsv(const std::string& filename) {
  // TODO: Implement CSV export
}

} // namespace hft
