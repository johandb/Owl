# Compiler en instellingen
CXX      := g++
AR       := ar
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -Iinclude
ARFLAGS  := rcs

# Mappen en output
SRC_DIR  := src
OBJ_DIR  := obj
LIB_DIR  := lib
TARGET   := $(LIB_DIR)/OwlBtree.a

# Bestanden automatisch vinden
SRCS     := $(wildcard $(SRC_DIR)/*.cpp)
OBJS     := $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))

.PHONY: all clean

all: $(TARGET)

# Statische library maken
$(TARGET): $(OBJS)
	@mkdir -p $(LIB_DIR)
	$(AR) $(ARFLAGS) $@ $^

# Object-bestanden compileren
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Opruimen
clean:
	rm -rf $(OBJ_DIR) $(LIB_DIR)

