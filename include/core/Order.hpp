#pragma once

#include "Types.hpp"

namespace hft {

struct Order {
  OrderId id{0};
  Side side{Side::UNKNOWN};
  Price price{0.0};
  Quantity qty{0};
  Quantity filled{0};
  Timestamp timestamp{0};

  Order() = default;
  Order(OrderId id_, Side side_, Price price_, Quantity qty_, Timestamp ts_)
    : id(id_), side(side_), price(price_), qty(qty_), filled(0), timestamp(ts_) {}

  Quantity remaining() const { 
    return std::max<Quantity>(0, qty - filled); 
  }

  bool isFilled() const { 
    return remaining() == 0 && qty > 0; 
  }

  bool isEmpty() const { 
    return qty == 0; 
  }
};

} // namespace hft
