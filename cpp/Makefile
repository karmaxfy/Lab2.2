CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude
SRC = $(wildcard src/*.cpp)
HEADERS = $(wildcard include/*.h)

all: lab2

lab2: $(SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRC) -o $@

clean:
	rm -f lab2

.PHONY: all clean
