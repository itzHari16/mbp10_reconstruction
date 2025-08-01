#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include <map>
#include <unordered_map>
#include <vector>
#include <string>
#include <tuple>
#include <cstdint>

struct Order {
    double price;
    int size;
    char side;
};

class OrderBook {
public:
    void addOrder(uint64_t order_id, double price, int size, char side);
    void cancelOrder(uint64_t order_id);
    void fillOrder(uint64_t order_id);
    void tradeOrder(uint64_t order_id, char side, double price, int size);

    void snapshotTopLevels(int depth,
                           std::vector<std::tuple<double, int, int>>& bids,
                           std::vector<std::tuple<double, int, int>>& asks);

    const std::map<double, std::vector<uint64_t>, std::greater<>>& getBidBook() const { return bid_book; }
    const std::map<double, std::vector<uint64_t>>& getAskBook() const { return ask_book; }

private:
    std::unordered_map<uint64_t, Order> order_map;
    std::map<double, std::vector<uint64_t>, std::greater<>> bid_book;
    std::map<double, std::vector<uint64_t>> ask_book;

    void removeOrderFromBook(uint64_t order_id, char side, double price);
};

#endif  // ORDERBOOK_H
