#include "core/Types.hpp"
#include "core/Order.hpp"
#include "core/Trade.hpp"
#include "core/Event.hpp"
#include "orderbook/OrderBook.hpp"
#include "matching/MatchingEngine.hpp"
#include "pnl/PnLTracker.hpp"
#include "market/MarketDataFeed.hpp"
#include "utils/Utilities.hpp"
#include <iostream>

using namespace hft;

int main() {
  std::cout << "HFT Simulator - Main Entry Point\n";
  std::cout << "================================\n\n";

  // Initialize components
  OrderBook orderBook;
  MatchingEngine matchingEngine(&orderBook);
  PnLTracker pnlTracker;

  // Create sample orders
  Order buyOrder{1, Side::BUY, 100.0, 100, getCurrentTimeNanos()};
  Order sellOrder{2, Side::SELL, 101.0, 100, getCurrentTimeNanos()};

  std::cout << "Adding BUY order: Price=100.0, Qty=100\n";
  orderBook.addOrder(buyOrder);

  std::cout << "Adding SELL order: Price=101.0, Qty=100\n";
  orderBook.addOrder(sellOrder);

  std::cout << "\nOrder Book State:\n";
  std::cout << "  Best Bid: " << orderBook.getBestBid() << "\n";
  std::cout << "  Best Ask: " << orderBook.getBestAsk() << "\n";
  std::cout << "  Total Orders: " << orderBook.getTotalOrders() << "\n";

  std::cout << "\nSimulator initialized successfully!\n";

  return 0;
}
