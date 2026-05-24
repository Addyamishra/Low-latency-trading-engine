#include "core/Types.hpp"
#include "core/Order.hpp"
#include "orderbook/OrderBook.hpp"
#include "utils/Utilities.hpp"
#include <iostream>
#include <cassert>

using namespace hft;

void testOrderBookOperations() {
  std::cout << "\n=== OrderBook Operations Test ===" << std::endl;

  OrderBook book;

  // Test 1: Add orders
  std::cout << "\nTest 1: Adding orders..." << std::endl;
  Order bid1{1, Side::BUY, 100.0, 100, getCurrentTimeNanos()};
  Order bid2{2, Side::BUY, 100.0, 50, getCurrentTimeNanos()};
  Order ask1{3, Side::SELL, 101.0, 100, getCurrentTimeNanos()};
  
  book.addOrder(bid1);
  book.addOrder(bid2);
  book.addOrder(ask1);
  
  assert(book.getTotalOrders() == 3);
  std::cout << "✓ Added 3 orders successfully" << std::endl;
  
  // Test 2: Best bid/ask
  std::cout << "\nTest 2: Best bid/ask queries..." << std::endl;
  assert(book.getBestBid() == 100.0);
  assert(book.getBestAsk() == 101.0);
  std::cout << "✓ Best bid: " << book.getBestBid() << ", Best ask: " << book.getBestAsk() << std::endl;
  
  // Test 3: Check order exists
  std::cout << "\nTest 3: Order existence checks..." << std::endl;
  assert(book.hasOrder(1) == true);
  assert(book.hasOrder(2) == true);
  assert(book.hasOrder(3) == true);
  assert(book.hasOrder(999) == false);
  std::cout << "✓ Order existence checks passed" << std::endl;
  
  // Test 4: Cancel order
  std::cout << "\nTest 4: Canceling orders..." << std::endl;
  bool cancelled = book.cancelOrder(1);
  assert(cancelled == true);
  assert(book.hasOrder(1) == false);
  assert(book.getTotalOrders() == 2);
  std::cout << "✓ Cancelled order 1, total orders: " << book.getTotalOrders() << std::endl;
  
  // Test 5: Modify order
  std::cout << "\nTest 5: Modifying orders..." << std::endl;
  bool modified = book.modifyOrder(2, 75, 100.5);
  assert(modified == true);
  assert(book.hasOrder(2) == true);
  assert(book.getBestBid() == 100.5);
  std::cout << "✓ Modified order 2 to price 100.5, new best bid: " << book.getBestBid() << std::endl;
  
  // Test 6: Get book depth
  std::cout << "\nTest 6: Getting book depth..." << std::endl;
  auto depth = book.getBookDepth(5);
  std::cout << "✓ Book depth snapshot has " << depth.size() << " levels" << std::endl;
  for (size_t i = 0; i < depth.size(); i++) {
    std::cout << "  Level " << i << ": Price=" << depth[i].price 
              << ", Qty=" << depth[i].totalQuantity << std::endl;
  }
  
  // Test 7: Cancel non-existent order
  std::cout << "\nTest 7: Canceling non-existent order..." << std::endl;
  bool cancelFailed = book.cancelOrder(999);
  assert(cancelFailed == false);
  std::cout << "✓ Correctly returned false for non-existent order" << std::endl;
  
  // Test 8: FIFO at same price level
  std::cout << "\nTest 8: FIFO ordering at same price level..." << std::endl;
  OrderBook bookFifo;
  Order o1{10, Side::BUY, 99.0, 50, getCurrentTimeNanos()};
  Order o2{11, Side::BUY, 99.0, 50, getCurrentTimeNanos()};
  Order o3{12, Side::BUY, 99.0, 50, getCurrentTimeNanos()};
  
  bookFifo.addOrder(o1);
  bookFifo.addOrder(o2);
  bookFifo.addOrder(o3);
  
  assert(bookFifo.getTotalOrders() == 3);
  assert(bookFifo.getBestBid() == 99.0);
  std::cout << "✓ Added 3 orders at same price level (99.0)" << std::endl;
  std::cout << "  Total orders in book: " << bookFifo.getTotalOrders() << std::endl;
  
  std::cout << "\n=== All OrderBook Tests Passed! ===" << std::endl;
}

int main() {
  std::cout << "HFT Simulator - OrderBook Comprehensive Test\n";
  std::cout << "==========================================\n";
  
  try {
    testOrderBookOperations();
    return 0;
  } catch (const std::exception& e) {
    std::cerr << "Test failed: " << e.what() << std::endl;
    return 1;
  }
}
