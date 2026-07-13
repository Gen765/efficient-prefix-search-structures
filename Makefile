CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pedantic
CPPFLAGS ?= -Isrc

ifeq ($(OS),Windows_NT)
	EXE := .exe
else
	EXE :=
endif

APP := prefix_search$(EXE)
TEST := test_tries$(EXE)
EXAMPLE := prefix_example$(EXE)
BENCHMARK := prefix_benchmark$(EXE)
HEADERS := src/AnyTrie.hh src/BaseTrie.hh src/HashTrie.hh src/RadixTrie.hh src/RadixHashTrie.hh

.PHONY: all app test example benchmark clean

all: app test

app: $(APP)

$(APP): src/main.cpp $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@

$(TEST): tests/test_tries.cpp $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@

test: $(TEST)
	./$(TEST)

$(EXAMPLE): examples/basic_usage.cpp $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@

example: $(EXAMPLE)
	./$(EXAMPLE)

$(BENCHMARK): benchmark/benchmark.cpp $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@

benchmark: $(BENCHMARK)
	./$(BENCHMARK) 20000 5

clean:
ifeq ($(OS),Windows_NT)
	cmd /C del /Q $(APP) $(TEST) $(EXAMPLE) $(BENCHMARK) 2>NUL
else
	$(RM) $(APP) $(TEST) $(EXAMPLE) $(BENCHMARK)
endif
