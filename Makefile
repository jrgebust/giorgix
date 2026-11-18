CXX = g++

#CXXFLAGS = -Wall -Wextra -g3 -O0 -fno-omit-frame-pointer -std=c++23 -Iinclude -fsanitize=address,undefined
CXXFLAGS = -Wall -Wextra -g3 -O3 -std=c++23 -Iinclude

#LDFLAGS = -fsanitize=address,undefined -lstdc++
LDFLAGS =

SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin

COMMON_SRCS = gamestate.cpp board.cpp piece.cpp square.cpp move.cpp
COMMON_OBJS = $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(COMMON_SRCS))

TARGETS = wgiorgix giorgix gdebug gperf gpositions

all: $(addprefix $(BIN_DIR)/,$(TARGETS))

$(BIN_DIR)/%: $(COMMON_OBJS) $(BUILD_DIR)/%.o | $(BIN_DIR)
	$(CXX) $^ $(LDFLAGS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR) $(BIN_DIR):
	mkdir -p $@

$(TARGETS): %: $(BIN_DIR)/% 
 
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

.SECONDARY: $(COMMON_OBJS) $(addprefix $(BUILD_DIR)/,$(addsuffix .o,$(TARGETS)))

.PHONY: all clean $(TARGETS)
