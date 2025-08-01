# MBP-10 Order Book Reconstruction

## Overview

This project reconstructs a Market By Price (MBP-10) order book from Market By Order (MBO) event data. It reads an input CSV file of MBO events (such as adds, cancels, fills, and resets) and produces an MBP-10 CSV file, displaying the top 10 bid and ask levels after every action.

## Project Structure

- **orderbook.h / orderbook.cpp**: Maintains the in-memory order book, processing all order actions and supporting efficient book snapshots.
- **csv_utils.h / csv_utils.cpp**: Supplies CSV row parsing and generates complete MBP output lines formatted as specified.
- **reconstruction_main.cpp**: Implements program control flow; reads the input file, processes each event, updates the book, computes MBP levels and correct depth for each event, and writes output.
- **Makefile**: Builds the project using `make`.
- **README.md**: This file, describing setup, usage, and design.
- **mbo.csv**: Example input file (not provided here, but used for testing).
- **mbp.csv**: Program output, showing the reconstructed MBP book for each event.

## How to Build

Use any modern C++ compiler (g++ version 7 or later recommended).

