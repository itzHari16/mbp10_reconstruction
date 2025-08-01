#ifndef CSV_UTILS_H
#define CSV_UTILS_H

#include <string>
#include <vector>
#include <tuple>

std::vector<std::string> splitCSVLine(const std::string& line);

std::string joinMBPRow(
    const std::vector<std::string>& base_cols,
    const std::vector<std::tuple<double, int, int>>& bids,
    const std::vector<std::tuple<double, int, int>>& asks,
    const std::string& symbol,
    const std::string& order_id
);

#endif  // CSV_UTILS_H
