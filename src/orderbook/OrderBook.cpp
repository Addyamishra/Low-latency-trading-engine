#include "orderbook/OrderBook.hpp"
#include <algorithm>

namespace hft {

OrderId OrderBook::addOrder(const Order& order) {
  if (order.side == Side::BUY) {
    bids[order.price].push(order);
  } else if (order.side == Side::SELL) {
    asks[order.price].push(order);
  }
  orderIndex[order.id] = order;
  orderLocations[order.id] = {order.side == Side::BUY, order.price};
  return order.id;
}

bool OrderBook::cancelOrder(OrderId id) {
  auto it = orderIndex.find(id);
  if (it == orderIndex.end()) {
    return false;
  }

  const auto& order = it->second;
  const auto& loc = orderLocations[id];

  // Remove from price level map
  if (loc.isBid && !bids[loc.price].empty()) {
    // Remove first matching order from the queue at this price level
    std::queue<Order> newQueue;
    bool found = false;
    while (!bids[loc.price].empty()) {
      Order front = bids[loc.price].front();
      bids[loc.price].pop();
      if (!found && front.id == id) {
        found = true;
      } else {
        newQueue.push(front);
      }
    }
    bids[loc.price] = newQueue;
    // Remove empty price level
    if (bids[loc.price].empty()) {
      bids.erase(loc.price);
    }
  } else if (!loc.isBid && !asks[loc.price].empty()) {
    // Remove first matching order from the queue at this price level
    std::queue<Order> newQueue;
    bool found = false;
    while (!asks[loc.price].empty()) {
      Order front = asks[loc.price].front();
      asks[loc.price].pop();
      if (!found && front.id == id) {
        found = true;
      } else {
        newQueue.push(front);
      }
    }
    asks[loc.price] = newQueue;
    // Remove empty price level
    if (asks[loc.price].empty()) {
      asks.erase(loc.price);
    }
  }

  orderIndex.erase(it);
  orderLocations.erase(id);
  return true;
}

bool OrderBook::modifyOrder(OrderId id, Quantity newQty, Price newPrice) {
  // Find the order before canceling
  auto it = orderIndex.find(id);
  if (it == orderIndex.end()) {
    return false;
  }

  // Save the old order
  Order modifiedOrder = it->second;
  modifiedOrder.qty = newQty;
  modifiedOrder.price = newPrice;

  // Cancel the old order
  cancelOrder(id);

  // Add the modified order
  addOrder(modifiedOrder);
  return true;
}

Price OrderBook::getBestBid() const {
  if (bids.empty()) {
    return 0.0;
  }
  return bids.begin()->first;
}

Price OrderBook::getBestAsk() const {
  if (asks.empty()) {
    return 0.0;
  }
  return asks.begin()->first;
}

std::vector<PriceLevel> OrderBook::getBookDepth(size_t levels) const {
  std::vector<PriceLevel> depth;

  // Add bid levels
  size_t count = 0;
  for (const auto& [price, queue] : bids) {
    if (count >= levels) break;
    Quantity totalQty = 0;
    // Calculate total without copying the queue
    for (auto q = queue; !q.empty(); q.pop()) {
      totalQty += q.front().remaining();
    }
    depth.push_back(PriceLevel(price));
    depth.back().totalQuantity = totalQty;
    depth.back().orderCount = queue.size();
    count++;
  }

  // Add ask levels
  count = 0;
  for (const auto& [price, queue] : asks) {
    if (count >= levels) break;
    Quantity totalQty = 0;
    // Calculate total without copying the queue
    for (auto q = queue; !q.empty(); q.pop()) {
      totalQty += q.front().remaining();
    }
    depth.push_back(PriceLevel(price));
    depth.back().totalQuantity = totalQty;
    depth.back().orderCount = queue.size();
    count++;
  }

  return depth;
}

} // namespace hft
