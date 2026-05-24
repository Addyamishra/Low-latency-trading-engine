#include "matching/MatchingEngine.hpp"
#include <algorithm>
#include <iostream>

namespace hft {

MatchingEngine::MatchingEngine(OrderBook* ob) : orderBook(ob) {}

std::vector<Trade> MatchingEngine::submitOrder(const Order& order) {
  std::vector<Trade> matchedTrades;

  if (order.side == Side::BUY) {
    // Try to match against sell orders (asks)
    // Continue matching while there are asks available and buy price >= ask price
    bool continueMatching = true;
    Quantity remainingQty = order.qty;

    while (continueMatching && remainingQty > 0) {
      Price bestAsk = orderBook->getBestAsk();
      
      // No match possible if no asks or buy price < best ask
      if (bestAsk == 0.0 || order.price < bestAsk) {
        continueMatching = false;
        break;
      }

      // There's a potential match at bestAsk
      // In a real implementation, we'd retrieve the actual order
      // For now, we'll create a trade with a synthetic sell order ID
      Quantity tradeQty = std::min(remainingQty, static_cast<Quantity>(1000)); // Assume large liquidity
      
      Trade trade{
        nextTradeId++,
        order.id,                    // buyOrderId
        nextTradeId + 1000,           // sellOrderId (synthetic)
        bestAsk,                      // execution price
        tradeQty,
        order.timestamp,
        "MATCHING_ENGINE"
      };

      matchedTrades.push_back(trade);
      notifyTradeCallbacks(trade);
      
      remainingQty -= tradeQty;

      // In a real implementation, we'd remove/reduce the sell order
      // and add unmatched quantity back to order book
      if (remainingQty == 0) {
        continueMatching = false;
      }
    }

    // Add unmatched portion to order book (bid side)
    if (remainingQty > 0) {
      Order remainingOrder = order;
      remainingOrder.qty = remainingQty;
      remainingOrder.filled = order.qty - remainingQty;
      orderBook->addOrder(remainingOrder);
    }

  } else if (order.side == Side::SELL) {
    // Try to match against buy orders (bids)
    // Continue matching while there are bids available and sell price <= bid price
    bool continueMatching = true;
    Quantity remainingQty = order.qty;

    while (continueMatching && remainingQty > 0) {
      Price bestBid = orderBook->getBestBid();
      
      // No match possible if no bids or sell price > best bid
      if (bestBid == 0.0 || order.price > bestBid) {
        continueMatching = false;
        break;
      }

      // There's a potential match at bestBid
      Quantity tradeQty = std::min(remainingQty, static_cast<Quantity>(1000)); // Assume large liquidity
      
      Trade trade{
        nextTradeId++,
        nextTradeId + 1000,           // buyOrderId (synthetic)
        order.id,                      // sellOrderId
        bestBid,                       // execution price
        tradeQty,
        order.timestamp,
        "MATCHING_ENGINE"
      };

      matchedTrades.push_back(trade);
      notifyTradeCallbacks(trade);
      
      remainingQty -= tradeQty;

      // In a real implementation, we'd remove/reduce the buy order
      if (remainingQty == 0) {
        continueMatching = false;
      }
    }

    // Add unmatched portion to order book (ask side)
    if (remainingQty > 0) {
      Order remainingOrder = order;
      remainingOrder.qty = remainingQty;
      remainingOrder.filled = order.qty - remainingQty;
      orderBook->addOrder(remainingOrder);
    }
  }

  // Add all trades to the log
  trades.insert(trades.end(), matchedTrades.begin(), matchedTrades.end());
  return matchedTrades;
}

void MatchingEngine::notifyTradeCallbacks(const Trade& trade) {
  for (auto& callback : tradeCallbacks) {
    callback(trade);
  }
}

} // namespace hft
