# Build:  make        Clean:  make clean        Parallel:  make -j4
# Recipe lines normally start with a TAB; .RECIPEPREFIX lets this file use '>' instead.
.RECIPEPREFIX = >
CXX      ?= g++
CXXFLAGS ?= -std=c++20 -Wall -Wextra -Wpedantic -O2
CPPFLAGS := -Iinclude
OBJ      := build/main.o build/stats.o

app: $(OBJ)
> $(CXX) $(CXXFLAGS) $^ -o $@

build/%.o: src/%.cpp include/stats.h | build
> $(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

build:
> mkdir -p build

clean:
> rm -rf build app

.PHONY: clean
