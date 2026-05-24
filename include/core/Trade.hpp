#pragma once

#include "Types.hpp"

namespace hft {

struct Trade {
  TradeId id{0};
  OrderId buyOrderId{0};
  OrderId sellOrderId{0};
  Price price{0.0};
  Quantity qty{0};
  Timestamp timestamp{0};
  std::string venue{""};

  Trade() = default;
  Trade(TradeId id_, OrderId buy_, OrderId sell_, Price p_, Quantity q_, Timestamp ts_, const std::string& v = "")
    : id(id_), buyOrderId(buy_), sellOrderId(sell_), price(p_), qty(q_), timestamp(ts_), venue(v) {}
};

} // namespace hft
