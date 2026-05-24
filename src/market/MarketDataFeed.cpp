#include "market/MarketDataFeed.hpp"
#include "utils/Utilities.hpp"
#include <fstream>
#include <sstream>

namespace hft {

bool MarketDataFeed::loadFromCSV(const std::string& filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    return false;
  }

  std::string line;
  while (std::getline(file, line)) {
    if (line.empty() || line[0] == '#') continue; // Skip empty lines and comments
    Event event = parseCSVLine(line);
    if (event.isValid()) {
      events.push_back(event);
    }
  }

  file.close();
  return true;
}

std::vector<Event> MarketDataFeed::getEventsAtTime(Timestamp ts) {
  std::vector<Event> result;
  for (const auto& event : events) {
    if (event.timestamp == ts) {
      result.push_back(event);
    }
  }
  return result;
}

Event MarketDataFeed::parseCSVLine(const std::string& line) {
  Event event;
  std::istringstream iss(line);
  std::string token;

  // Parse: timestamp,type,orderId,side,price,qty
  std::vector<std::string> tokens;
  while (std::getline(iss, token, ',')) {
    tokens.push_back(token);
  }

  if (tokens.size() < 6) {
    return event; // Invalid
  }

  try {
    event.timestamp = std::stoull(tokens[0]);
    event.type = stringToEventType(tokens[1]);
    event.orderId = std::stoull(tokens[2]);
    event.side = stringToSide(tokens[3]);
    event.price = std::stod(tokens[4]);
    event.qty = std::stoll(tokens[5]);
  } catch (...) {
    return event; // Invalid
  }

  return event;
}

} // namespace hft
