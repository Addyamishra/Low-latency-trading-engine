#pragma once

#include "core/Types.hpp"
#include "core/Trade.hpp"
#include "orderbook/OrderBook.hpp"
#include "matching/MatchingEngine.hpp"
#include <string>
#include <map>

namespace hft {

struct Position {
  std::string symbol;
  Quantity quantity{0};
  double avgCost{0.0};
  double realizedPnL{0.0};
  double unrealizedPnL{0.0};
  std::vector<Trade> trades;

  Position() = default;
  explicit Position(const std::string& sym) : symbol(sym) {}

  double totalPnL() const { return realizedPnL + unrealizedPnL; }
  bool isFlat() const { return quantity == 0; }
  bool isLong() const { return quantity > 0; }
  bool isShort() const { return quantity < 0; }

  void updateFromTrade(const Trade& trade, bool isBuyer);
};

class PnLTracker {
public:
  PnLTracker() = default;
  ~PnLTracker() = default;

  // Update on trade
  void onTrade(const Trade& trade, const std::string& symbol, bool isBuyer);

  // Update market price
  void updateMarketPrice(const std::string& symbol, Price price);

  // Query
  Position getPosition(const std::string& symbol) const;
  double getRealizedPnL() const;
  double getUnrealizedPnL() const;
  double getTotalPnL() const;

  // Reporting
  void exportToCsv(const std::string& filename);

private:
  std::map<std::string, Position> positions;
  std::map<std::string, Price> marketPrices;
};

} // namespace hft
