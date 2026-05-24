#include "core/Types.hpp"
#include "core/Order.hpp"
#include "core/Trade.hpp"
#include "core/Event.hpp"
#include "orderbook/OrderBook.hpp"
#include "orderbook/PriceLevel.hpp"
#include "utils/Utilities.hpp"
#include <iostream>

using namespace hft;

int main() {
  std::cout << "=== HFT Simulator - Compilation Test ===" << std::endl;

  // Test Type aliases
  OrderId oid = 1;
  Price p = 100.5;
  Quantity q = 100;
  Timestamp ts = getCurrentTimeNanos();
  std::cout << "✓ Type aliases working" << std::endl;

  // Test Order
  Order order{oid, Side::BUY, p, q, ts};
  std::cout << "✓ Order created: remaining=" << order.remaining() << std::endl;

  // Test Trade
  Trade trade{1, oid, 2, p, q, ts, "EX"};
  std::cout << "✓ Trade created: id=" << trade.id << std::endl;

  // Test Event
  Event event;
  event.type = EventType::ADD;
  event.orderId = oid;
  event.side = Side::BUY;
  event.qty = q;
  event.price = p;
  event.timestamp = ts;
  std::cout << "✓ Event valid: " << (event.isValid() ? "yes" : "no") << std::endl;

  // Test PriceLevel
  PriceLevel level(p);
  level.addQuantity(q);
  std::cout << "✓ PriceLevel created: qty=" << level.totalQuantity << std::endl;

  // Test OrderBook
  OrderBook book;
  book.addOrder(order);
  std::cout << "✓ OrderBook: total orders=" << book.getTotalOrders() << std::endl;
  std::cout << "✓ OrderBook: best bid=" << book.getBestBid() << std::endl;

  // Test Utilities
  std::cout << "✓ sideToString(BUY)=" << sideToString(Side::BUY) << std::endl;
  std::cout << "✓ formatPrice(100.50)=" << formatPrice(100.5) << std::endl;

  std::cout << "\n=== All Tests Passed ===" << std::endl;
  return 0;
}
