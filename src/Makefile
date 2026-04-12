CXX := g++
CXXFLAGS := -std=c++20 -Wall -Werror -Wextra

# Пути к директориям
GRAPH_DIR := ./s21_graph
ALGORITHMS_DIR := ./s21_graph_algorithms
TESTS_DIR := ./tests

# Исходные файлы для библиотек
GRAPH_SRCS := $(wildcard $(GRAPH_DIR)/*.cpp)
ALGORITHMS_SRCS := $(wildcard $(ALGORITHMS_DIR)/*.cpp)
ALL_SRCS := $(GRAPH_SRCS) $(ALGORITHMS_SRCS)

# Объектные файлы
GRAPH_OBJS := $(GRAPH_SRCS:.cpp=.o)
ALGORITHMS_OBJS := $(ALGORITHMS_SRCS:.cpp=.o)
ALL_OBJS := $(ALL_SRCS:.cpp=.o)

# Целевые библиотеки
GRAPH_TARGET := s21_graph.a
ALGORITHMS_TARGET := s21_graph_algorithms.a
FULL_TARGET := s21_full.a

# Консольное приложение
APP_DIR := .
APP_SRCS := main.cpp
APP_TARGET := graph_app


all: s21_graph s21_graph_algorithms test app

# Сборка библиотеки s21_graph
s21_graph : $(GRAPH_OBJS)
	ar rcs $(GRAPH_TARGET) $^

# Сборка библиотеки s21_graph_algorithms
s21_graph_algorithms : $(ALGORITHMS_OBJS)
	ar rcs $(ALGORITHMS_TARGET) $^

# Полная библиотека (обе вместе)
s21_full: $(ALL_OBJS)
	ar rcs $(FULL_TARGET) $^

# Правило для компиляции .cpp в .o
%.o : %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Сборка консольного приложения
app: $(APP_TARGET)

$(APP_TARGET): $(APP_SRCS) s21_graph s21_graph_algorithms
	$(CXX) $(CXXFLAGS) -o $@ $(APP_SRCS) -L. -l:s21_graph.a -l:s21_graph_algorithms.a

clean:
	rm -rf $(GRAPH_DIR)/*.o $(GRAPH_DIR)/*.gcno $(GRAPH_DIR)/*.gcda
	rm -rf $(ALGORITHMS_DIR)/*.o $(ALGORITHMS_DIR)/*.gcno $(ALGORITHMS_DIR)/*.gcda
	rm -rf $(TESTS_DIR)/*.o $(TESTS_DIR)/*.gcno $(TESTS_DIR)/*.gcda 
	rm -rf ./test ./test_coverage ./*.a coverage.info coverage.filtered.info
	rm -rf ./coverage-report ./temporary.txt ./$(APP_TARGET)

# --- Обычная сборка тестов ---
TCXXFLAGS = -std=c++20 -Wall -Werror -Wextra -pthread
TINCLUDES = -I./$(GRAPH_DIR) -I./$(ALGORITHMS_DIR)

# Все тестовые файлы
TEST_SRCS = $(wildcard $(TESTS_DIR)/*_test.cpp)
TEST_OBJS = $(TEST_SRCS:.cpp=.o)

TLDFLAGS = -L.
TLIBS = -lgtest -lgtest_main -l:s21_graph.a -l:s21_graph_algorithms.a

TTARGET = test

test: $(TTARGET)

$(TTARGET): $(TEST_OBJS) s21_graph s21_graph_algorithms
	$(CXX) $(TCXXFLAGS) -o $@ $(TEST_OBJS) $(TLDFLAGS) $(TLIBS)

# Правило для компиляции тестовых .cpp в .o
$(TESTS_DIR)/%.o: $(TESTS_DIR)/%.cpp
	$(CXX) $(TCXXFLAGS) $(TINCLUDES) -c $< -o $@

# --- Сборка библиотек с покрытием ---
CXXFLAGS_COVERAGE := $(CXXFLAGS) --coverage -O0 -g

# Объектные файлы с покрытием
GRAPH_OBJS_COVERAGE := $(GRAPH_SRCS:.cpp=.gcov.o)
ALGORITHMS_OBJS_COVERAGE := $(ALGORITHMS_SRCS:.cpp=.gcov.o)
ALL_OBJS_COVERAGE := $(GRAPH_OBJS_COVERAGE) $(ALGORITHMS_OBJS_COVERAGE)

# Библиотеки с покрытием
GRAPH_TARGET_COVERAGE := s21_graph_coverage.a
ALGORITHMS_TARGET_COVERAGE := s21_graph_algorithms_coverage.a
FULL_TARGET_COVERAGE := s21_full_coverage.a

coverage_lib: $(GRAPH_TARGET_COVERAGE) $(ALGORITHMS_TARGET_COVERAGE)

# Сборка библиотеки s21_graph с покрытием
$(GRAPH_TARGET_COVERAGE): $(GRAPH_OBJS_COVERAGE)
	ar rcs $@ $^

# Сборка библиотеки s21_graph_algorithms с покрытием
$(ALGORITHMS_TARGET_COVERAGE): $(ALGORITHMS_OBJS_COVERAGE)
	ar rcs $@ $^

# Полная библиотека с покрытием
$(FULL_TARGET_COVERAGE): $(ALL_OBJS_COVERAGE)
	ar rcs $@ $^

# Правило для компиляции .cpp в .gcov.o
%.gcov.o: %.cpp
	$(CXX) $(CXXFLAGS_COVERAGE) -c $< -o $@

# --- Сборка тестов с покрытием ---
# Все тестовые файлы для покрытия
TEST_SRCS_COVERAGE = $(wildcard $(TESTS_DIR)/*_test.cpp)
TESTS_COVERAGE_OBJS = $(TEST_SRCS_COVERAGE:.cpp=.gcov.o)
TEST_COVERAGE_TARGET = test_coverage

$(TESTS_DIR)/%.gcov.o: $(TESTS_DIR)/%.cpp
	$(CXX) $(CXXFLAGS_COVERAGE) $(TINCLUDES) -c $< -o $@

$(TEST_COVERAGE_TARGET): $(TESTS_COVERAGE_OBJS) $(GRAPH_TARGET_COVERAGE) $(ALGORITHMS_TARGET_COVERAGE)
	$(CXX) $(CXXFLAGS_COVERAGE) -o $@ $(TESTS_COVERAGE_OBJS) $(TLDFLAGS) -lgtest -lgtest_main -l:$(GRAPH_TARGET_COVERAGE) -l:$(ALGORITHMS_TARGET_COVERAGE)

# --- Генерация HTML отчёта ---
coverage_html: $(TEST_COVERAGE_TARGET)
	./$(TEST_COVERAGE_TARGET)
	lcov --capture --directory $(GRAPH_DIR) --directory $(ALGORITHMS_DIR) --directory $(TESTS_DIR) --output-file coverage.info
	lcov --remove coverage.info '/usr/*' '*/tests/*' --output-file coverage.filtered.info
	genhtml coverage.filtered.info --output-directory coverage-report
	@echo "Coverage report generated in ./coverage-report/index.html"

# --- Полная цель для покрытия ---
coverage: coverage_lib coverage_html

# Для обратной совместимости
graph_only: s21_graph
algorithms_only: s21_graph_algorithms

# Форматирование
clang:
	cp ../materials/linters/.clang-format .
	find . -name "*.cpp" -o -name "*.h" -o -name "*.tpp" | xargs clang-format -i
	find . -name "*.cpp" -o -name "*.h" -o -name "*.tpp" | xargs clang-format -n
	rm -f .clang-format