CC          := gcc
CFLAGS      := -std=c11 -Wall -Werror -Wextra 
LDFLAGS     := -lncursesw
CHECK_FLAGS := -lcheck -lm -lpthread -lrt -lsubunit

GCOV_FLAGS = -fprofile-arcs -ftest-coverage
BRICK       := brick_game/tetris
GUI         := gui/cli
BUILD       := build
GAME_DIR    := bin
DIST        := tetris_dist


SRC         := $(BRICK)/backend.c $(BRICK)/figures.c $(BRICK)/matrix_utils.c main.c $(GUI)/frontend.c
OBJ         := $(SRC:%.c=$(BUILD)/%.o)
TARGET      := $(GAME_DIR)/tetris.out


TEST_SRC    := tests/test_tetris.c $(BRICK)/backend.c $(BRICK)/figures.c $(BRICK)/matrix_utils.c
TEST_OBJ    := $(TEST_SRC:%.c=$(BUILD)/%.o)
TEST_TARGET := $(BUILD)/tests.out

all: install

install: $(TARGET)
	./$(TARGET)

$(TARGET): $(OBJ)
	mkdir -p $(GAME_DIR)
	$(CC) $(GCOV_FLAGS) $(OBJ) -o $@ $(LDFLAGS)

$(BUILD)/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(GCOV_FLAGS) $(CFLAGS) -c $< -o $@

test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(TEST_OBJ)
	$(CC) $(GCOV_FLAGS) $(TEST_OBJ) -o $@ $(CHECK_FLAGS) $(LDFLAGS)

gcov_report: test
	lcov -t "gcov_report" -o res.info -c -d .
	genhtml -o report res.info
	rm -f *.gcda *.gcno res.info

dvi:
	doxygen Doxyfile
	xdg-open documentation/html/index.html || open documentation/html/index.html || true

dist: $(DIST).tar.gz

$(DIST).tar.gz: clean
	mkdir -p $(DIST)
	cp -r brick_game gui tests Makefile Doxyfile README.md $(DIST)/ 2>/dev/null || true
	tar -czf $@ $(DIST)
	rm -rf $(DIST)

clean:
	rm -rf  documentation/html documentation/latex $(BUILD) $(GAME_DIR) $(TEST_TARGET) *.gcda *.gcno *.info report $(DIST)*

uninstall:
	rm -rf $(GAME_DIR) $(BUILD)


format:
	cp ../materials/linters/.clang-format .
	find . -name "*.c" -o -name "*.h" | xargs clang-format -i
	rm .clang-format

check_style:
	cp ../materials/linters/.clang-format .
	-clang-format -n $(wildcard *.c *.h brick_game/tetris/*.c brick_game/tetris/*.h gui/cli/*.c gui/cli/*.h tests/*.c)
	rm .clang-format


cppcheck:
	cppcheck --enable=all --std=c11 --check-level=exhaustive --disable=information --suppress=missingIncludeSystem --suppress=missingInclude --suppress=checkersReport .

valgrind: $(TEST_TARGET)
	valgrind --tool=memcheck --leak-check=yes ./$(TEST_TARGET)

rebuild: clean all

.PHONY: all install test gcov_report dvi dist clean uninstall clang rebuild cppcheck valgrind