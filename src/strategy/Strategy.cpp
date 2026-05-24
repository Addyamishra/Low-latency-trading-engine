#include "strategy/Strategy.hpp"

namespace hft {

OrderId Strategy::submitOrder(Side side, Price price, Quantity qty, Timestamp ts) {
  Order order{0, side, price, qty, ts};
  // In a real implementation, this would interact with the matching engine
  // For now, just return a dummy ID
  return 1;
}

bool Strategy::cancelOrder(OrderId id) {
  // In a real implementation, this would cancel the order in the order book
  return true;
}

} // namespace hft
