GPP = g++
FLAGS = -Wall -Werror -Wextra -std=c++17
CPP = $(wildcard bin/sources/*.cpp)
HPP = $(wildcard bin/headers/*.hpp)
BUILD = build/
OBJ = $(wildcard $(BUILD)*.o)
TARGET = $(BUILD)LoggingMessages

all: $(TARGET)

$(TARGET): $(CPP) | $(BUILD)
	$(GPP) $(FLAGS) $^ -o $@
	rm -rf $(OBJ)
	./$(TARGET)

$(BUILD):
	mkdir -p $@

dvi:
	doxygen Doxyfile
	@echo "Documentation generated"

clean:
	rm -rf $(BUILD)
