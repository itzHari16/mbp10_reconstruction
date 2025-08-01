#include "orderbook.h"
#include "csv_utils.h"
#include <fstream>
#include <iostream>
#include <cmath>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: ./reconstruction <input_file>\n";
        return 1;
    }

    std::ifstream infile(argv[1]);
    if (!infile.is_open()) {
        std::cerr << "Error: Cannot open input file " << argv[1] << "\n";
        return 1;
    }

    std::ofstream outfile("mbp.csv");
    if (!outfile.is_open()) {
        std::cerr << "Error: Cannot open output file mbp.csv\n";
        return 1;
    }

    std::string mbp_header =
        "ts_recv,ts_event,rtype,publisher_id,instrument_id,action,side,depth,price,size,flags,ts_in_delta,sequence,"
        "bid_px_00,bid_sz_00,bid_ct_00,ask_px_00,ask_sz_00,ask_ct_00,"
        "bid_px_01,bid_sz_01,bid_ct_01,ask_px_01,ask_sz_01,ask_ct_01,"
        "bid_px_02,bid_sz_02,bid_ct_02,ask_px_02,ask_sz_02,ask_ct_02,"
        "bid_px_03,bid_sz_03,bid_ct_03,ask_px_03,ask_sz_03,ask_ct_03,"
        "bid_px_04,bid_sz_04,bid_ct_04,ask_px_04,ask_sz_04,ask_ct_04,"
        "bid_px_05,bid_sz_05,bid_ct_05,ask_px_05,ask_sz_05,ask_ct_05,"
        "bid_px_06,bid_sz_06,bid_ct_06,ask_px_06,ask_sz_06,ask_ct_06,"
        "bid_px_07,bid_sz_07,bid_ct_07,ask_px_07,ask_sz_07,ask_ct_07,"
        "bid_px_08,bid_sz_08,bid_ct_08,ask_px_08,ask_sz_08,ask_ct_08,"
        "bid_px_09,bid_sz_09,bid_ct_09,ask_px_09,ask_sz_09,ask_ct_09,"
        "symbol,order_id";

    outfile << mbp_header << "\n";

    std::string line;
    if (!std::getline(infile, line)) {
        std::cerr << "Input file empty or missing header.\n";
        return 1;
    }

    OrderBook ob;
    while (std::getline(infile, line)) {
        if (line.empty()) continue;

        auto fields = splitCSVLine(line);
        if (fields.size() < 15) {
            std::cerr << "Skipping malformed line (insufficient columns): " << line << "\n";
            continue;
        }

        std::string action = fields[5];
        char side = fields[6].empty() ? 'N' : fields[6][0];

        std::string symbol = fields[14];
        std::string orderIdStr = fields[10];

        std::vector<std::string> base_cols;
        base_cols.push_back(fields[0]);
        base_cols.push_back(fields[1]);
        base_cols.push_back(fields[2]);
        base_cols.push_back(fields[3]);
        base_cols.push_back(fields[4]);
        base_cols.push_back(fields[5]);
        base_cols.push_back(fields[6]);

        if (action == "R") {
            std::vector<std::tuple<double, int, int>> bids, asks;
            ob.snapshotTopLevels(10, bids, asks);

            base_cols.push_back("0");
            base_cols.push_back(fields[7]);
            base_cols.push_back(fields[8]);
            base_cols.push_back(fields[11]);
            base_cols.push_back(fields[12]);
            base_cols.push_back(fields[13]);

            std::string output_row = joinMBPRow(base_cols, bids, asks, symbol, orderIdStr);
            outfile << output_row << "\n";
            continue;
        }

        if (fields[7].empty() || fields[8].empty() || fields[10].empty()) {
            std::cerr << "Skipping line due to empty numeric field(s): " << line << "\n";
            continue;
        }

        double price = 0.0;
        int size = 0;
        uint64_t order_id = 0;
        try {
            price = std::stod(fields[7]);
            size = std::stoi(fields[8]);
            order_id = std::stoull(fields[10]);
        } catch (const std::exception& e) {
            std::cerr << "Skipping line due to conversion error: " << e.what() << "\nLine: " << line << "\n";
            continue;
        }

        if (action == "A")
            ob.addOrder(order_id, price, size, side);
        else if (action == "C")
            ob.cancelOrder(order_id);
        else if (action == "F")
            ob.fillOrder(order_id);
        else if (action == "T" && side != 'N')
            ob.tradeOrder(order_id, side, price, size);

        std::vector<std::tuple<double, int, int>> bids, asks;
        ob.snapshotTopLevels(10, bids, asks);

        int depth_val = 0;
        if (side == 'B') {
            int level = 0;
            bool found = false;
            const auto& bid_book = ob.getBidBook();
            for (const auto& [px, _] : bid_book) {
                if (std::fabs(px - price) < 1e-9) {
                    depth_val = level;
                    found = true;
                    break;
                }
                ++level;
            }
            if (!found) depth_val = 0;
        } else if (side == 'A') {
            int level = 0;
            bool found = false;
            const auto& ask_book = ob.getAskBook();
            for (const auto& [px, _] : ask_book) {
                if (std::fabs(px - price) < 1e-9) {
                    depth_val = level;
                    found = true;
                    break;
                }
                ++level;
            }
            if (!found) depth_val = 0;
        } else {
            depth_val = 0;
        }

        base_cols.push_back(std::to_string(depth_val));
        base_cols.push_back(fields[7]);
        base_cols.push_back(fields[8]);
        base_cols.push_back(fields[11]);
        base_cols.push_back(fields[12]);
        base_cols.push_back(fields[13]);

        std::string output_row = joinMBPRow(base_cols, bids, asks, symbol, orderIdStr);
        outfile << output_row << "\n";
    }

    infile.close();
    outfile.close();
    return 0;
}
