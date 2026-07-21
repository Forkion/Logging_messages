GPP = g++
CPP_FLAGS = -Wall -Werror -Wextra -std=c++17
GTEST_FLAGS = -lgtest -lgtest_main
LIB = $(wildcard bin/lib/sources/*.cpp)
APP = $(wildcard bin/app/sources/*.cpp)
TESTS = $(wildcard bin/tests/sources/*.cpp)
#LIB = $(wildcard bin/lib/headers/*.hpp)
BUILD = build/
OBJ = $(wildcard $(BUILD)*.o)
TARGET = $(BUILD)LoggingMessages

all: $(TARGET)

$(TARGET): $(LIB) | $(BUILD)
	$(GPP) $(CPP_FLAGS) $^ -o $@
	rm -rf $(OBJ)
	./$(TARGET)

$(BUILD):
	mkdir -p $@

tests: $(TESTS) $(LIB)
	$(GPP) $(CPP_FLAGS) $^ -o $@ $(GTEST_FLAGS)
	./$@

dvi:
	doxygen Doxyfile
	@echo "Documentation generated"

clean:
	rm -rf $(BUILD)
