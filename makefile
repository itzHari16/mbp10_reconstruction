CXX = g++
CXXFLAGS = -std=c++17 -O2

all: reconstruction_hari

reconstruction_hari: reconstruction_main.o orderbook.o csv_utils.o
	$(CXX) $(CXXFLAGS) -o reconstruction_hari reconstruction_main.o orderbook.o csv_utils.o


reconstruction_main.o: reconstruction_main.cpp orderbook.h csv_utils.h
	$(CXX) $(CXXFLAGS) -c reconstruction_main.cpp

orderbook.o: orderbook.cpp orderbook.h
	$(CXX) $(CXXFLAGS) -c orderbook.cpp

csv_utils.o: csv_utils.cpp csv_utils.h
	$(CXX) $(CXXFLAGS) -c csv_utils.cpp

clean:
	rm -f *.o reconstruction



