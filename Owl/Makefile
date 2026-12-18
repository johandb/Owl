CXX      := g++
AR       := ar
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -MMD -MP -Iinclude
ARFLAGS  := rcs
LDLIBS   := -lncurses

SRC_DIR   := src
INC_DIR   := include
BUILD_DIR := build
LIB_DIR   := lib
BIN_DIR   := bin

LIB_TARGET  := $(LIB_DIR)/libowl.a
TEST_TARGET := $(BIN_DIR)/OwlTest

ALL_SRCS  := $(wildcard $(SRC_DIR)/*.cpp)
TEST_SRCS := $(wildcard $(SRC_DIR)/OwlTest.cpp OwlTest.cpp)
LIB_SRCS  := $(filter-out $(SRC_DIR)/OwlTest.cpp, $(ALL_SRCS))

LIB_OBJS  := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(LIB_SRCS))
TEST_OBJS := $(patsubst %.cpp,$(BUILD_DIR)/test_%.o,$(notdir $(TEST_SRCS)))
DEPS      := $(LIB_OBJS:.o=.d) $(TEST_OBJS:.o=.d)

vpath %.cpp . $(SRC_DIR)

.PHONY: all lib test run clean

all: $(LIB_TARGET) $(TEST_TARGET)

lib: $(LIB_TARGET)

test: $(TEST_TARGET)

$(LIB_TARGET): $(LIB_OBJS) | $(LIB_DIR)
	$(AR) $(ARFLAGS) $@ $^

$(TEST_TARGET): $(TEST_OBJS) $(LIB_TARGET) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(TEST_OBJS) -L$(LIB_DIR) -lowl $(LDLIBS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/test_%.o: %.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR) $(LIB_DIR) $(BIN_DIR):
	mkdir -p $@

run: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -rf $(BUILD_DIR) $(LIB_DIR) $(BIN_DIR)

-include $(DEPS)
