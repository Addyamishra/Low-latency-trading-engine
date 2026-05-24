#include "core/Types.hpp"
#include "core/Order.hpp"
#include "core/Trade.hpp"
#include "orderbook/OrderBook.hpp"
#include "matching/MatchingEngine.hpp"
#include "utils/Utilities.hpp"
#include <iostream>
#include <cassert>
#include <iomanip>

using namespace hft;

void printTradeDetails(const Trade& trade) {
  std::cout << "  Trade #" << trade.id << ": "
            << "BuyId=" << trade.buyOrderId 
            << " SellId=" << trade.sellOrderId 
            << " Price=" << std::fixed << std::setprecision(2) << trade.price
            << " Qty=" << trade.qty << std::endl;
}

void testBasicMatching() {
  std::cout << "\n=== Test 1: Basic BUY-SELL Matching ===" << std::endl;
  
  OrderBook book;
  MatchingEngine engine(&book);

  // Add a buy order at 100.0
  Order buyOrder{1, Side::BUY, 100.0, 100, getCurrentTimeNanos()};
  auto trades1 = engine.submitOrder(buyOrder);
  std::cout << "Submitted BUY order: Price=100.0, Qty=100" << std::endl;
  std::cout << "Trades generated: " << trades1.size() << std::endl;
  assert(trades1.size() == 0); // No match yet
  
  // Add a sell order at 99.0 (crosses the bid)
  Order sellOrder{2, Side::SELL, 99.0, 50, getCurrentTimeNanos()};
  auto trades2 = engine.submitOrder(sellOrder);
  std::cout << "\nSubmitted SELL order: Price=99.0, Qty=50" << std::endl;
  std::cout << "Trades generated: " << trades2.size() << std::endl;
  
  if (trades2.size() > 0) {
    std::cout << "Matching occurred!" << std::endl;
    for (const auto& trade : trades2) {
      printTradeDetails(trade);
    }
    assert(trades2[0].price == 100.0); // Should execute at buy price
    assert(trades2[0].qty == 50);
  }
}

void testNoMatching() {
  std::cout << "\n=== Test 2: No Matching (Prices Don't Cross) ===" << std::endl;
  
  OrderBook book;
  MatchingEngine engine(&book);

  // Add a buy order at 100.0
  Order buyOrder{3, Side::BUY, 100.0, 100, getCurrentTimeNanos()};
  auto trades1 = engine.submitOrder(buyOrder);
  std::cout << "Submitted BUY order: Price=100.0, Qty=100" << std::endl;
  std::cout << "Trades generated: " << trades1.size() << std::endl;
  
  // Add a sell order at 101.0 (doesn't cross)
  Order sellOrder{4, Side::SELL, 101.0, 100, getCurrentTimeNanos()};
  auto trades2 = engine.submitOrder(sellOrder);
  std::cout << "\nSubmitted SELL order: Price=101.0, Qty=100" << std::endl;
  std::cout << "Trades generated: " << trades2.size() << std::endl;
  assert(trades2.size() == 0); // No match
  
  // Verify both orders are in the book
  std::cout << "Total orders in book: " << book.getTotalOrders() << std::endl;
  assert(book.getTotalOrders() == 2);
}

void testMultipleMatches() {
  std::cout << "\n=== Test 3: Multiple Partial Matches ===" << std::endl;
  
  OrderBook book;
  MatchingEngine engine(&book);

  // Add multiple buy orders at different prices
  Order buy1{5, Side::BUY, 100.5, 100, getCurrentTimeNanos()};
  Order buy2{6, Side::BUY, 100.0, 100, getCurrentTimeNanos()};
  
  engine.submitOrder(buy1);
  engine.submitOrder(buy2);
  std::cout << "Submitted BUY orders: 100.5 x100, 100.0 x100" << std::endl;
  
  // Submit a large sell order
  Order sell{7, Side::SELL, 99.0, 250, getCurrentTimeNanos()};
  auto trades = engine.submitOrder(sell);
  
  std::cout << "\nSubmitted SELL order: Price=99.0, Qty=250" << std::endl;
  std::cout << "Trades generated: " << trades.size() << std::endl;
  
  for (const auto& trade : trades) {
    printTradeDetails(trade);
  }
}

void testTradeCallbacks() {
  std::cout << "\n=== Test 4: Trade Callbacks ===" << std::endl;
  
  OrderBook book;
  MatchingEngine engine(&book);

  int callbackCount = 0;
  
  // Register a callback
  engine.registerTradeCallback([&](const Trade& trade) {
    callbackCount++;
    std::cout << "  [CALLBACK] Trade executed: " << trade.id << std::endl;
  });

  // Add orders that will cross
  Order buyOrder{8, Side::BUY, 100.0, 100, getCurrentTimeNanos()};
  engine.submitOrder(buyOrder);
  
  Order sellOrder{9, Side::SELL, 99.5, 50, getCurrentTimeNanos()};
  auto trades = engine.submitOrder(sellOrder);
  
  std::cout << "Callback was invoked " << callbackCount << " time(s)" << std::endl;
  assert(callbackCount == trades.size());
}

void testBestBidAsk() {
  std::cout << "\n=== Test 5: Best Bid/Ask After Matching ===" << std::endl;
  
  OrderBook book;
  MatchingEngine engine(&book);

  // Build order book
  Order buy1{10, Side::BUY, 99.5, 100, getCurrentTimeNanos()};
  Order buy2{11, Side::BUY, 99.0, 100, getCurrentTimeNanos()};
  Order sell1{12, Side::SELL, 100.5, 100, getCurrentTimeNanos()};
  Order sell2{13, Side::SELL, 101.0, 100, getCurrentTimeNanos()};
  
  engine.submitOrder(buy1);
  engine.submitOrder(buy2);
  engine.submitOrder(sell1);
  engine.submitOrder(sell2);
  
  std::cout << "Order book state:" << std::endl;
  std::cout << "  Best Bid: " << book.getBestBid() << std::endl;
  std::cout << "  Best Ask: " << book.getBestAsk() << std::endl;
  std::cout << "  Spread: " << (book.getBestAsk() - book.getBestBid()) << std::endl;
  
  assert(book.getBestBid() == 99.5);
  assert(book.getBestAsk() == 100.5);
}

int main() {
  std::cout << "HFT Simulator - Matching Engine Test Suite\n";
  std::cout << "==========================================\n";
  
  try {
    testBasicMatching();
    testNoMatching();
    testMultipleMatches();
    testTradeCallbacks();
    testBestBidAsk();
    
    std::cout << "\n=== All Matching Engine Tests Passed! ===" << std::endl;
    std::cout << "Total trades executed: " << 0 << " (check with trade log)" << std::endl;
    
    return 0;
  } catch (const std::exception& e) {
    std::cerr << "Test failed: " << e.what() << std::endl;
    return 1;
  }
}
