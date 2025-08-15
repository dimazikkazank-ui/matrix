UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S), Linux)
    CFLAGS += -D__linux__ -Wall -Werror -Wextra -std=c11
    TEST_LIBS = -lcheck_pic -lrt -lm -lpthread -lsubunit
    COVERAGE_LIBS = -lgcov
endif

ifeq ($(UNAME_S), Darwin)
    CFLAGS += -D__APPLE__ -Wall -Werror -Wextra -std=c11
    TEST_LIBS = -lcheck -lm -lpthread
    COVERAGE_LIBS = 
endif

CC = gcc
LINK_FLAGS = --coverage
SRC = ready_func.c
OBJ = $(SRC:.c=.o)
OBJ_COV = $(SRC:.c=.cov.o)
TEST_SRC = tests.c
TEST_OBJ = $(TEST_SRC:.c=.o)
TEST_OBJ_COV = $(TEST_SRC:.c=.cov.o)

.PHONY: all clean test gcov_report clang rebuild valgrind

all: s21_matrix.a

s21_matrix.a: $(OBJ)
	ar rcs $@ $^
	ranlib $@

s21_matrix_cov.a: $(OBJ_COV)
	ar rcs $@ $^
	ranlib $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.cov.o: %.c
	$(CC) $(CFLAGS) $(LINK_FLAGS) -c $< -o $@

test: $(TEST_OBJ) s21_matrix.a
	$(CC) $(CFLAGS) $^ -o $@ $(TEST_LIBS)
	./test

run_test: $(TEST_OBJ_COV) s21_matrix_cov.a
	$(CC) $(CFLAGS) $^ -o $@ $(TEST_LIBS) $(LINK_FLAGS) $(COVERAGE_LIBS)
	./run_test

gcov_report: run_test
	lcov --capture --directory ./ --output-file coverage.info --ignore-errors source
	genhtml coverage.info --output-directory report
	xdg-open report/index.html || open report/index.html

clang:
	cp ../materials/linters/.clang-format .
	clang-format -i *.c *.h
	rm -rf .clang-format

clean:
	rm -f *.o *.cov.o *.a *.gcno *.gcda *.info *.log test run_test
	rm -f */*.o */*.cov.o */*.a */*.gcno */*.gcda
	rm -rf report test.dSYM run_test.dSYM

rebuild: clean all