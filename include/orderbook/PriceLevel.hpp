#pragma once

#include "core/Types.hpp"
#include <cstddef>

namespace hft {

struct PriceLevel {
  Price price{0.0};
  Quantity totalQuantity{0};
  size_t orderCount{0};

  PriceLevel() = default;
  PriceLevel(Price p) : price(p) {}

  void addQuantity(Quantity q) {
    totalQuantity += q;
    orderCount++;
  }

  void removeQuantity(Quantity q) {
    totalQuantity -= q;
    if (orderCount > 0) orderCount--;
  }

  bool isEmpty() const {
    return totalQuantity == 0;
  }
};

} // namespace hft
