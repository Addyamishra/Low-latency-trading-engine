cmake_minimum_required(VERSION 3.16)

project(hftsim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(include)

set(CORE_SOURCES
    src/orderbook/OrderBook.cpp
    src/matching/MatchingEngine.cpp
    src/strategy/Strategy.cpp
    src/strategy/SimpleStrategy.cpp
    src/market/MarketDataFeed.cpp
    src/pnl/PnLTracker.cpp
)

add_executable(hftsim
    src/main.cpp
    ${CORE_SOURCES}
)

add_executable(orderbook_test
    tests/orderbook_test.cpp
    ${CORE_SOURCES}
)