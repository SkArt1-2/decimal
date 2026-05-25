# Определяем систему и пути
OS := $(shell uname -s)
CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
GCOV_FLAGS = --coverage
T_FLAGS = -lcheck -lm -lpthread

# Для macOS подтягиваем пути brew
ifeq ($(OS),Darwin)
    CHECK_PATH = $(shell brew --prefix check)
    CFLAGS += -I$(CHECK_PATH)/include
    LDFLAGS += -L$(CHECK_PATH)/lib
endif

# Директории и файлы
D_TEST = tests/
LIB_SRC = $(wildcard s21_*.c)
TESTS_SRC = $(wildcard $(D_TEST)*.c)

# Имена целей
T1 = s21_decimal.a
T2 = test_exe

.PHONY: all clean test gcov_report

all: $(T1)

# Сборка статической библиотеки
$(T1):
	$(CC) $(CFLAGS) -c $(LIB_SRC)
	ar rcs $@ *.o
	rm -f *.o

# Тесты БЕЗ покрытия (цель test)
test: $(T1)
	$(CC) $(CFLAGS) $(LIB_SRC) $(TESTS_SRC) $(LDFLAGS) $(T_FLAGS) -o $(T2)
	./$(T2)

# Сборка и запуск тестов с покрытием
$(T2): clean
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $(LIB_SRC) $(TESTS_SRC) $(LDFLAGS) $(T_FLAGS) -o $(T2)
	./$(T2)

# Генерация отчета
gcov_report: $(T2)
	mkdir -p report
	lcov -c -d . --no-external -o report/full.info
	lcov --include "$(shell pwd)/s21_*.c" -a report/full.info -o report/filtered.info
	genhtml -o report report/filtered.info
	@if [ "$(OS)" = "Darwin" ]; then open report/index.html; else xdg-open report/index.html; fi
	@echo "Отчет создан в папке report/index.html"

# Полная очистка
clean:
	rm -rf *.o *.a *.gcno *.gcda *.info $(T2) report/
	rm -rf $(D_TEST)*.o $(D_TEST)*.gcno $(D_TEST)*.gcda