#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <chrono>
#include <optional>
#include <sstream>
#include <iomanip>
#include <algorithm>

namespace hft {

// Type aliases
using OrderId = uint64_t;
using TradeId = uint64_t;
using Price = double;
using Quantity = int64_t;
using Timestamp = uint64_t; // nanoseconds since epoch

// Enums
enum class Side { BUY, SELL, UNKNOWN };
enum class EventType { ADD, CANCEL, MODIFY, EXTERNAL, SIGNAL, INVALID };
enum class ExecutionProfileType { IDEAL, REALISTIC, POOR };

} // namespace hft
