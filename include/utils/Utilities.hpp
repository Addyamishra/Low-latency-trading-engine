#pragma once

#include "core/Types.hpp"
#include <sstream>
#include <iomanip>
#include <chrono>

namespace hft {

// String conversion utilities
inline std::string sideToString(Side s) {
  switch (s) {
    case Side::BUY: return "BUY";
    case Side::SELL: return "SELL";
    default: return "UNKNOWN";
  }
}

inline Side stringToSide(const std::string& s) {
  if (s == "BUY" || s == "buy") return Side::BUY;
  if (s == "SELL" || s == "sell") return Side::SELL;
  return Side::UNKNOWN;
}

inline std::string eventTypeToString(EventType t) {
  switch (t) {
    case EventType::ADD: return "ADD";
    case EventType::CANCEL: return "CANCEL";
    case EventType::MODIFY: return "MODIFY";
    case EventType::EXTERNAL: return "EXTERNAL";
    case EventType::SIGNAL: return "SIGNAL";
    default: return "INVALID";
  }
}

inline EventType stringToEventType(const std::string& s) {
  if (s == "ADD") return EventType::ADD;
  if (s == "CANCEL") return EventType::CANCEL;
  if (s == "MODIFY") return EventType::MODIFY;
  if (s == "EXTERNAL") return EventType::EXTERNAL;
  if (s == "SIGNAL") return EventType::SIGNAL;
  return EventType::INVALID;
}

// Formatting utilities
inline std::string formatPrice(Price p) {
  std::ostringstream ss;
  ss << std::fixed << std::setprecision(2) << p;
  return ss.str();
}

inline std::string formatQuantity(Quantity q) {
  return std::to_string(q);
}

// Time utilities
inline Timestamp getCurrentTimeNanos() {
  using namespace std::chrono;
  return static_cast<Timestamp>(
    duration_cast<nanoseconds>(
      high_resolution_clock::now().time_since_epoch()
    ).count()
  );
}

} // namespace hft
