CXX      := g++
AR       := ar
INC_DIR  := include -I../OwlBtree/include
CXXFLAGS := -std=c++14 -O2 -Wall -Wextra -MMD -MP -D_XOPEN_SOURCE_EXTENDED=1 -I$(INC_DIR)
ARFLAGS  := rcs
LDLIBS   := -lncursesw -lcurl

SRC_DIR   := src
TST_DIR   := ../OwlTest
BTREE_DIR := ../OwlBtree
BUILD_DIR := build
LIB_DIR   := lib
BIN_DIR   := bin

LIB_TARGET   := $(LIB_DIR)/owllib.a
BTREE_TARGET := $(BTREE_DIR)/lib/OwlBtree.a
TEST_TARGET  := $(BIN_DIR)/OwlTest

ALL_SRCS  := $(wildcard $(SRC_DIR)/*.cpp)
TEST_SRCS := $(wildcard $(TST_DIR)/OwlTest.cpp)
LIB_SRCS  := $(filter-out $(SRC_DIR)/OwlTest.cpp, $(ALL_SRCS))

LIB_OBJS  := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(LIB_SRCS))
TEST_OBJS := $(patsubst $(TST_DIR)/%.cpp,$(BUILD_DIR)/test_%.o,$(TEST_SRCS))
DEPS      := $(LIB_OBJS:.o=.d) $(TEST_OBJS:.o=.d)

.PHONY: all lib test run clean btree

all: $(LIB_TARGET) $(TEST_TARGET)

lib: $(LIB_TARGET)

test: $(TEST_TARGET)

btree:
	$(MAKE) -C $(BTREE_DIR)

$(BTREE_TARGET):
	$(MAKE) -C $(BTREE_DIR)

$(LIB_TARGET): $(LIB_OBJS)
	@mkdir -p $(@D)
	$(AR) $(ARFLAGS) $@ $^

$(TEST_TARGET): $(TEST_OBJS) $(LIB_TARGET) $(BTREE_TARGET)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(TEST_OBJS) $(LIB_TARGET) $(BTREE_TARGET) $(LDLIBS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/test_%.o: $(TST_DIR)/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -rf $(BUILD_DIR) $(LIB_DIR) $(BIN_DIR)
	$(MAKE) -C $(BTREE_DIR) clean

-include $(DEPS)

