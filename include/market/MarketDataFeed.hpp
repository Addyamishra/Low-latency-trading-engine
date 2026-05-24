#pragma once

#include "core/Types.hpp"
#include "core/Event.hpp"
#include <vector>
#include <string>

namespace hft {

class MarketDataFeed {
public:
  MarketDataFeed() = default;
  ~MarketDataFeed() = default;

  // Load events from CSV
  bool loadFromCSV(const std::string& filename);

  // Get all events
  const std::vector<Event>& getEvents() const { return events; }

  // Get next event(s) at a given timestamp
  std::vector<Event> getEventsAtTime(Timestamp ts);

private:
  std::vector<Event> events;

  Event parseCSVLine(const std::string& line);
};

} // namespace hft
