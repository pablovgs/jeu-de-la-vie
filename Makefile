CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Isrc
LIBS = -lsfml-graphics -lsfml-window -lsfml-system

CORE = $(wildcard src/core/*.cpp) $(wildcard src/console/*.cpp)
TEST_CORE = $(filter-out src/core/game.cpp,$(CORE))
GUI = $(wildcard src/gui/*.cpp)
TESTS = $(wildcard src/tests/*.cpp)

all: gameoflife

gameoflife: $(CORE) $(GUI) main.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LIBS)

test: $(TEST_CORE) $(TESTS)
	$(CXX) $(CXXFLAGS) $^ -o run_tests
	./run_tests

clean:
	rm -f gameoflife run_tests

.PHONY: all test clean