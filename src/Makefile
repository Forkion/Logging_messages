GPP = g++
GPP_FLAGS = -Wall -Werror -Wextra -std=c++17 -fPIC
GTEST_FLAGS = -lgtest -lpthread -lgtest_main
GCOV_FLAGS = -fprofile-arcs -ftest-coverage --coverage
VALGRIND_FLAGS = --tool=memcheck --leak-check=full --show-leak-kinds=all --track-origins=yes -q

BUILD = build/
GCOV = $(BUILD)gcov_report/
BUILD_TEST = $(BUILD)test
TARGET = $(BUILD)LoggingMessages
OBJ_PATH = bin/obj/
LIB = bin/lib/
LIB_SO = build/lib.so
DOXYGEN = doxygen/

LIB_CPP = $(wildcard bin/lib/sources/*.cpp)
APP_CPP = $(wildcard bin/app/sources/*.cpp)
ALL_CPP = $(LIB) $(APP)
TESTS_CPP = $(wildcard bin/tests/sources/*.cpp)
LIB_PATSUBST = $(LIB)sources/%.cpp
OBJ_PATSUBST = $(OBJ_PATH)%.o
LIB_OBJ = $(patsubst $(LIB_PATSUBST), $(OBJ_PATSUBST), $(LIB_CPP))


all: lib install start

$(BUILD):
	@mkdir -p $@

lib: $(LIB_SO)

$(LIB_SO): $(LIB_OBJ) | $(BUILD)
	$(GPP) -shared $^ -o $@

install: $(TARGET)

$(TARGET): $(APP_CPP) $(LIB_SO) | $(BUILD)
	$(GPP) $(GPP_FLAGS) $^ -o $@ -L$(BUILD) -l:lib.so -Wl,-rpath=$(BUILD) -lpthread

$(OBJ_PATH):
	@mkdir -p $@


$(LIB_OBJ): $(OBJ_PATSUBST): $(LIB_PATSUBST) | $(OBJ_PATH)
	$(GPP) $(GPP_FLAGS) -c $< -o $@

start: $(LIB_SO) $(TARGET)
	@./$(TARGET)

test: $(TESTS_CPP) $(LIB_SO) | $(BUILD)
	$(GPP) $(GPP_FLAGS) $^ -o $(BUILD_TEST) $(GTEST_FLAGS) -L$(BUILD) -l:lib.so -Wl,-rpath=$(BUILD) -lpthread
	./$(BUILD_TEST)
	@rm $(BUILD_TEST) test_roundtrip.txt

valgrind_test: $(TESTS_CPP) $(LIB_SO) | $(BUILD)
	$(GPP) $(GPP_FLAGS) $^ -o $(BUILD)valgrind_test $(GTEST_FLAGS) -L$(BUILD) -l:lib.so -Wl,-rpath=$(BUILD) -lpthread
	valgrind $(VALGRIND_FLAGS) ./$(BUILD)valgrind_test
	@rm $(BUILD)valgrind_test test_roundtrip.txt

gcov_report: $(TESTS_CPP) $(LIB_CPP)
	mkdir -p $(GCOV)
	$(GPP) $(GPP_FLAGS) -g -fno-inline $^ -o $(GCOV)test $(GTEST_FLAGS) $(GCOV_FLAGS) -lpthread
	./$(GCOV)test 2>/dev/null || true
	@gcov $(GCOV)*.gcda 2>/dev/null || true
	@lcov -t "gcov_report" -o $(GCOV)test.info --no-external -c -d . --ignore-errors mismatch 2>/dev/null || true
	@genhtml -o $(GCOV)coverage $(GCOV)test.info --ignore-errors empty 2>/dev/null || true
	@echo "Coverage report: $(GCOV)coverage/index.html"
	@rm -rf *.gcda *.gcno *.gcov $(GCOV)*.gcda $(GCOV)*.gcno $(GCOV)*.gcov
	@rm test_roundtrip.txt

dvi:
	doxygen Doxyfile
	@echo "Documentation generated"

dist:
	@mkdir -p dist
	@tar -czvf dist/Logging_messages.tar.gz \
		Doxyfile Dockerfile Makefile ../REAMDE.md bin/ \
		--transform 's,^,Logging_messages/src/,'
	@echo "Distribution package created: dist/BrickGame.tar.gz"

clang:
	@clang-format --style=Google -i \
		bin/app/sources/*.cpp bin/app/headers/*.hpp \
		bin/lib/sources/*.cpp bin/lib/headers/*.hpp \
		bin/tests/sources/*.cpp bin/tests/headers/*.hpp

check_clang:
	@clang-format --style=Google -n \
		bin/app/sources/*.cpp bin/app/headers/*.hpp \
		bin/lib/sources/*.cpp bin/lib/headers/*.hpp \
		bin/tests/sources/*.cpp bin/tests/headers/*.hpp

clean:
	@rm -rf $(BUILD)* $(OBJ_PATH)* $(LIB_SO) *.txt dist $(DOXYGEN)
