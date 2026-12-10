CXX = g++
CXXFLAGS = -std=c++23 -Wall -Wextra -O3

SRC_DIR = src
BUILD_DIR = build

TARGET = $(BUILD_DIR)/astar

SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))
DEPS = $(OBJECTS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)

rebuild: clean
	$(MAKE) all

-include $(DEPS)

.PHONY: all clean rebuild