#include "csv_utils.h"
#include <sstream>
#include <iomanip>

std::vector<std::string> splitCSVLine(const std::string& line) {
    std::vector<std::string> result;
    std::istringstream ss(line);
    std::string token;
    while (std::getline(ss, token, ',')) {
        result.push_back(token);
    }
    return result;
}

std::string joinMBPRow(
    const std::vector<std::string>& base_cols,
    const std::vector<std::tuple<double, int, int>>& bids,
    const std::vector<std::tuple<double, int, int>>& asks,
    const std::string& symbol,
    const std::string& order_id
) {
    std::ostringstream out;
    for (const auto& col : base_cols) {
        out << col << ",";
    }
    for (int i = 0; i < 10; ++i) {
        if (i < static_cast<int>(bids.size())) {
            auto [px, sz, ct] = bids[i];
            out << std::fixed << std::setprecision(2) << px << "," << sz << "," << ct << ",";
        } else {
            out << "0,0,0,";
        }
        if (i < static_cast<int>(asks.size())) {
            auto [px, sz, ct] = asks[i];
            out << std::fixed << std::setprecision(2) << px << "," << sz << "," << ct << ",";
        } else {
            out << "0,0,0,";
        }
    }
    std::string str = out.str();
    if (!str.empty() && str.back() == ',') {
        str.pop_back();
    }
    str += "," + symbol + "," + order_id;
    return str;
}
