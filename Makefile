CXX = g++
CONFIG ?= release

CXXFLAGS = -Wall -Wextra -std=c++23 -Iinclude -MMD -MP
LDFLAGS =

SRC_DIR = src
BUILD_DIR = build/$(CONFIG)

# Build configurations
ifeq ($(CONFIG),release)
    CXXFLAGS += -O3 -DNDEBUG
    BIN_DIR = bin
else ifeq ($(CONFIG),debug)
    CXXFLAGS += -O0 -g3 -fno-omit-frame-pointer
    BIN_DIR = bin/debug
else ifeq ($(CONFIG),sanitize)
    CXXFLAGS += -O1 -g3 -fno-omit-frame-pointer
    CXXFLAGS += -fsanitize=address,undefined
    LDFLAGS += -fsanitize=address,undefined
    BIN_DIR = bin/sanitize
else
    $(error Unknown configuration: $(CONFIG))
endif

COMMON_SRCS = gamestate.cpp board.cpp piece.cpp square.cpp move.cpp
COMMON_OBJS = $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(COMMON_SRCS))

TARGETS = wgiorgix giorgix gdebug gperf gpositions
TARGET_OBJS = $(addprefix $(BUILD_DIR)/,$(addsuffix .o,$(TARGETS)))

all: $(addprefix $(BIN_DIR)/,$(TARGETS))

$(BIN_DIR)/%: $(COMMON_OBJS) $(BUILD_DIR)/%.o | $(BIN_DIR)
	$(CXX) $^ $(LDFLAGS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR) $(BIN_DIR):
	mkdir -p $@

$(TARGETS): %: $(BIN_DIR)/%

clean:
	rm -rf $(BUILD_DIR)
	rm -f $(addprefix $(BIN_DIR)/,$(TARGETS))

clean-all:
	rm -rf build bin

.SECONDARY: $(COMMON_OBJS) $(TARGET_OBJS)

.PHONY: all clean clean-all $(TARGETS)

# Automatically generated header dependencies
-include $(COMMON_OBJS:.o=.d) $(TARGET_OBJS:.o=.d)
