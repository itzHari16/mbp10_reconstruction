#include "orderbook.h"
#include <algorithm>

void OrderBook::addOrder(uint64_t order_id, double price, int size, char side) {
    order_map[order_id] = {price, size, side};
    if (side == 'B') {
        bid_book[price].push_back(order_id);
    } else if (side == 'A') {
        ask_book[price].push_back(order_id);
    }
}

void OrderBook::removeOrderFromBook(uint64_t order_id, char side, double price) {
    if (side == 'B') {
        auto it = bid_book.find(price);
        if (it != bid_book.end()) {
            auto& vec = it->second;
            vec.erase(std::remove(vec.begin(), vec.end(), order_id), vec.end());
            if (vec.empty()) bid_book.erase(it);
        }
    } else if (side == 'A') {
        auto it = ask_book.find(price);
        if (it != ask_book.end()) {
            auto& vec = it->second;
            vec.erase(std::remove(vec.begin(), vec.end(), order_id), vec.end());
            if (vec.empty()) ask_book.erase(it);
        }
    }
}

void OrderBook::cancelOrder(uint64_t order_id) {
    auto it = order_map.find(order_id);
    if (it != order_map.end()) {
        removeOrderFromBook(order_id, it->second.side, it->second.price);
        order_map.erase(it);
    }
}

void OrderBook::fillOrder(uint64_t order_id) {
    cancelOrder(order_id);
}

void OrderBook::tradeOrder(uint64_t order_id, char side, double /*price*/, int size) {
    auto it = order_map.find(order_id);
    if (it != order_map.end()) {
        it->second.size -= size;
        if (it->second.size <= 0) {
            cancelOrder(order_id);
        }
    }
}

void OrderBook::snapshotTopLevels(int depth,
                                  std::vector<std::tuple<double, int, int>>& bids,
                                  std::vector<std::tuple<double, int, int>>& asks) {
    bids.clear();
    asks.clear();

    int count = 0;
    for (const auto& [price, orders] : bid_book) {
        if (count >= depth) break;
        int total_size = 0;
        for (uint64_t id : orders) {
            auto it = order_map.find(id);
            if (it != order_map.end()) total_size += it->second.size;
        }
        bids.emplace_back(price, total_size, static_cast<int>(orders.size()));
        ++count;
    }

    count = 0;
    for (const auto& [price, orders] : ask_book) {
        if (count >= depth) break;
        int total_size = 0;
        for (uint64_t id : orders) {
            auto it = order_map.find(id);
            if (it != order_map.end()) total_size += it->second.size;
        }
        asks.emplace_back(price, total_size, static_cast<int>(orders.size()));
        ++count;
    }
}
