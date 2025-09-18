CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -pedantic -pthread

INCLUDE_DIR = include
SRC_DIR     = src
BIN         = pi

SRCS = $(SRC_DIR)/main.cpp $(SRC_DIR)/montecarlo.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(BIN)

$(BIN): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.cpp $(INCLUDE_DIR)/montecarlo.hpp
	$(CXX) $(CXXFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

clean:
	rm -f $(SRC_DIR)/*.o $(BIN)

.PHONY: all clean
