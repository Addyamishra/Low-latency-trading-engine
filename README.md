# HFT Trading Engine

A C++ project that simulates the core components of a high-frequency trading system. The project focuses on how exchanges process orders internally, including order book management, trade matching, execution flow, and strategy testing.

The goal of this project is not to build a production-grade exchange, but to understand low-latency trading systems, backend architecture, and event-driven programming using modern C++.

## Features

### Order Book

- Maintains bid and ask price levels efficiently
- Supports fast best bid and best ask lookup
- FIFO execution for orders placed at the same price
- Uses ordered STL containers for price management

### Matching Engine

- Implements price-time priority matching
- Supports partial fills and multiple trade executions
- Automatically matches incoming orders against resting liquidity
- Generates trade events through callbacks

### Strategy Framework

- Base interface for implementing trading strategies
- Event-driven notifications for market activity
- Designed for easy strategy extension

### Market Data Feed

- Reads historical market data from CSV files
- Simulates live event processing
- Parses order and trade events into the engine

### P&L Tracking

- Tracks open positions and executed trades
- Calculates running profit and loss
- Designed for future analytics support

## Architecture

The project follows a modular and clean C++17 design using only the Standard Template Library.

Key architectural ideas:

- Event-driven simulation loop
- Modular engine components
- Observer pattern for strategy notifications
- No third-party dependencies
- Cross-platform compatibility

## Build Instructions

```bash
cmake -S . -B build
cmake --build build
```

## Running Tests

```bash
./build/orderbook_test
./build/matching_engine_test
```

## Running the Simulator

```bash
./build/hftsim
```

## Project Progress

### Completed

#### Phase 1 — Core Order Book

- Type aliases and enums
- Bid/ask management
- FIFO order handling
- Efficient price-level storage

#### Phase 2 — Matching Engine

- Trade execution engine
- Partial fill support
- Price-time priority logic
- Trade callback system

### In Progress

#### Phase 3 — Strategy Integration

- Strategy lifecycle support
- Live order submission
- Order cancellation support

### Planned

#### Phase 4 — Analytics and Export

- CSV trade export
- Position reports
- Performance metrics
  - Sharpe ratio
  - Drawdown
  - Win rate

## Technical Stack

| Component     | Details            |
|---------------|--------------------|
| Language      | C++17              |
| Compiler      | g++ / clang++      |
| Dependencies  | STL only           |
| Platforms     | Linux, macOS, Windows |
| Time Unit     | Nanoseconds        |

## Example Usage

### Basic Order Book Operations

```cpp
#include "orderbook/OrderBook.hpp"

hft::OrderBook orderBook;

hft::Order buyOrder{
    1001,
    hft::Side::BUY,
    100.00,
    50,
    0,
    1000000000
};

orderBook.addOrder(buyOrder);

auto bestBid = orderBook.getBestBid();
auto bestAsk = orderBook.getBestAsk();
```

### Matching Engine Example

```cpp
#include "matching/MatchingEngine.hpp"

hft::MatchingEngine engine(orderBook);

engine.registerTradeCallback(
    [](const hft::Trade& trade) {
        std::cout
            << "Trade Executed: "
            << trade.price
            << " x "
            << trade.qty
            << std::endl;
    }
);

hft::Order sellOrder{
    1002,
    hft::Side::SELL,
    100.00,
    30,
    0,
    1000000100
};

auto trades = engine.submitOrder(sellOrder);
```

## Testing

The project contains multiple test suites for validating engine behavior.

### Included Tests

1. `orderbook_test.cpp`
   - Core order book functionality

2. `orderbook_detailed_test.cpp`
   - Advanced order book scenarios

3. `matching_engine_test.cpp`
   - Matching logic verification
   - Partial fills
   - Callback testing

### Sample Output

```bash
$ ./matching_engine_test

Test 1: Basic BUY-SELL Matching
Test 2: Non-crossing prices
Test 3: Multiple partial matches
Test 4: Callback notifications
Test 5: Best bid/ask integrity
```

## Internal Design

### Order Book Structure

#### Bid Side

```cpp
std::map<Price,
         std::queue<Order>,
         std::greater<Price>>
```

#### Ask Side

```cpp
std::map<Price,
         std::queue<Order>>
```

This keeps:

- bids sorted from highest to lowest
- asks sorted from lowest to highest

## Matching Logic

- BUY orders consume the lowest ASK prices
- SELL orders consume the highest BID prices
- The resting order price becomes the trade price
- Remaining quantities stay in the order book after partial fills

## Performance Targets

| Operation           | Complexity |
| ------------------- | ---------- |
| Insert Order        | O(log N)   |
| Cancel Order        | O(1)       |
| Best Bid/Ask Lookup | O(1)       |
| Match Execution     | O(log P)   |

Where `P` is the number of active price levels.

## Future Improvements

Planned upgrades include:

- Multithreaded matching engine
- Lock-free queues
- Latency simulation
- FIX protocol support
- Market replay functionality
- Risk management module
- Visualization dashboard

## Motivation

This project was built to understand how modern exchanges and trading systems work internally while improving knowledge of:

- low-latency programming
- event-driven backend systems
- trading infrastructure
- performance-oriented C++ design

## Author

Addya Mishra

## References

- C++ STL documentation — cppreference.com
- Order book mechanics — Wikipedia
- High-frequency trading overview — Wikipedia


