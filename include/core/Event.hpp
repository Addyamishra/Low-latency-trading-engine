#pragma once

#include "Types.hpp"
#include <map>

namespace hft {

struct Event {
  OrderId id{0};
  EventType type{EventType::INVALID};
  Timestamp timestamp{0};
  OrderId orderId{0};
  Side side{Side::UNKNOWN};
  Price price{0.0};
  Quantity qty{0};
  std::map<std::string, std::string> metadata;

  Event() = default;

  bool isValid() const {
    switch (type) {
      case EventType::ADD:
        return orderId != 0 && side != Side::UNKNOWN && qty > 0 && price >= 0.0;
      case EventType::CANCEL:
        return orderId != 0;
      case EventType::MODIFY:
        return orderId != 0 && (qty > 0 || price >= 0.0);
      case EventType::EXTERNAL:
      case EventType::SIGNAL:
        return timestamp > 0;
      default:
        return false;
    }
  }
};

} // namespace hft
