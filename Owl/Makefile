CXX      := g++
AR       := ar
INC_DIR  := include
CXXFLAGS := -std=c++14 -O2 -Wall -Wextra -MMD -MP -D_XOPEN_SOURCE_EXTENDED=1 -I$(INC_DIR)
ARFLAGS  := rcs
LDLIBS   := -lncursesw

SRC_DIR   := src
TST_DIR   := ../OwlTest
BUILD_DIR := build
LIB_DIR   := lib
BIN_DIR   := bin

LIB_TARGET  := $(LIB_DIR)/owllib.a
TEST_TARGET := $(BIN_DIR)/OwlTest

ALL_SRCS  := $(wildcard $(SRC_DIR)/*.cpp)
TEST_SRCS := $(wildcard $(TST_DIR)/OwlTest.cpp)
LIB_SRCS  := $(filter-out $(SRC_DIR)/OwlTest.cpp, $(ALL_SRCS))

LIB_OBJS  := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(LIB_SRCS))
TEST_OBJS := $(patsubst $(TST_DIR)/%.cpp,$(BUILD_DIR)/test_%.o,$(TEST_SRCS))
DEPS      := $(LIB_OBJS:.o=.d) $(TEST_OBJS:.o=.d)

.PHONY: all lib test run clean

all: $(LIB_TARGET) $(TEST_TARGET)

lib: $(LIB_TARGET)

test: $(TEST_TARGET)

$(LIB_TARGET): $(LIB_OBJS) | $(LIB_DIR)
	$(AR) $(ARFLAGS) $@ $^

$(TEST_TARGET): $(TEST_OBJS) $(LIB_TARGET) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(TEST_OBJS) $(LIB_TARGET) $(LDLIBS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/test_%.o: $(TST_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR) $(LIB_DIR) $(BIN_DIR):
	mkdir -p $@

run: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -rf $(BUILD_DIR) $(LIB_DIR) $(BIN_DIR)

-include $(DEPS)
