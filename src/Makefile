GPP = g++
FLAGS = -Wall -Werror -Wextra -std=c++17
CPP = $(wildcard bin/sources/*.cpp)
HPP = $(wildcard bin/headers/*.hpp)
BUILD = build/
OBJ = $(wildcard $(BUILD)*.o)
TARGET = $(BUILD)LoggingMessages

all: $(TARGET)

$(TARGET): $(CPP) | $(BUILD)
	$(GPP) $(FLAGS) $^ -o $@ && ./$(TARGET) & rm -rf $(OBJ)  // Для теста, переделать

$(BUILD):
	mkdir -p $@

clean:
	rm -rf $(BUILD)
