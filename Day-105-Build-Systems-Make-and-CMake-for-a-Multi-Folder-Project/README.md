# Day 105 · Build Systems: Make and CMake for a Multi-Folder Project

_Advanced C++ and Tooling_

Real projects split code into `include/` (headers) and `src/` (sources), and build with a tool instead of typing long g++ commands.

## Make
A **Makefile** lists targets, their dependencies and the commands to build them; only changed files are rebuilt.
```make
app: main.o stats.o
	g++ main.o stats.o -o app
```
Recipe lines must start with a **TAB** (this lesson uses `.RECIPEPREFIX = >` so the file works even if an editor turns tabs into spaces). Variables: `CXX`, `CXXFLAGS`, automatic variables `$@` (target), `$<` (first dependency), `$^` (all dependencies). `make`, `make clean`, `make -j8`.

## CMake
The cross-platform standard: generates Makefiles, Ninja files or Visual Studio solutions.
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```
Key commands: `cmake_minimum_required`, `project`, `set(CMAKE_CXX_STANDARD 20)`, `add_library`, `add_executable`, `target_include_directories`, `target_link_libraries`, `target_compile_options`, `enable_testing` + `add_test`, `FetchContent` for dependencies.

Debug vs release: `-O0 -g` vs `-O2 -DNDEBUG`.

## Examples

### The library header  ([`include/stats.h`](include/stats.h))

```cpp
#pragma once
#include <span>
#include <string>

namespace stats {
double mean(std::span<const double> xs);
double stddev(std::span<const double> xs);
double percentile(std::span<const double> xs, double p);   // p in [0, 100]
std::string summary(std::span<const double> xs);
}
```

### The library implementation  ([`src/stats.cpp`](src/stats.cpp))

```cpp
#include "stats.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <sstream>
#include <vector>

namespace stats {
double mean(std::span<const double> xs) {
    return xs.empty() ? 0 : std::accumulate(xs.begin(), xs.end(), 0.0) / static_cast<double>(xs.size());
}

double stddev(std::span<const double> xs) {
    double m = mean(xs), s = 0;
    for (double x : xs) s += (x - m) * (x - m);
    return xs.empty() ? 0 : std::sqrt(s / static_cast<double>(xs.size()));
}

double percentile(std::span<const double> xs, double p) {
    if (xs.empty()) return 0;
    std::vector<double> v(xs.begin(), xs.end());
    std::sort(v.begin(), v.end());
    double rank = p / 100 * static_cast<double>(v.size() - 1);
    auto lo = static_cast<std::size_t>(rank);
    std::size_t hi = std::min(lo + 1, v.size() - 1);
    return v[lo] + (v[hi] - v[lo]) * (rank - static_cast<double>(lo));
}

std::string summary(std::span<const double> xs) {
    std::ostringstream os;
    os << "n=" << xs.size() << " mean=" << mean(xs) << " sd=" << stddev(xs) << " p50=" << percentile(xs, 50) << " p95=" << percentile(xs, 95);
    return os.str();
}
}
```

### The program that uses the library  ([`src/main.cpp`](src/main.cpp))

```cpp
// Compile: g++ src/main.cpp src/stats.cpp -Iinclude -o app
// Run: ./app (Windows: app.exe)   or simply: make && ./app   or the CMake commands in the README
#include <iostream>
#include <vector>

#include "stats.h"

int main() {
    std::vector<double> loadKw{42.1, 45.3, 39.8, 51.2, 61.0, 58.4, 47.7, 44.9, 72.3, 49.5};
    std::cout << stats::summary(loadKw) << '\n';
    std::cout << "95th percentile demand: " << stats::percentile(loadKw, 95) << " kW\n";
}
```

### The Makefile  ([`Makefile`](Makefile))

```makefile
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
```

### The CMake build  ([`CMakeLists.txt`](CMakeLists.txt))

```cmake
cmake_minimum_required(VERSION 3.20)
project(GridStats LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(stats src/stats.cpp)
target_include_directories(stats PUBLIC include)
target_compile_options(stats PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>)

add_executable(app src/main.cpp)
target_link_libraries(app PRIVATE stats)

# cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
# cmake --build build
# ./build/app        (Windows: build\Release\app.exe)
```

## Practice

1. Add a `tests` target to the Makefile that builds and runs a test program.
2. Add a second library `units` (unit conversions) and link it in CMake.
3. Build in Debug and Release and compare the executable sizes and speed.
4. Use `FetchContent` to download a JSON library and use it.

---

[⬅ Day 104](../Day-104-Undefined-Behaviour-and-Sanitizers/README.md) · [🏠 Home](../README.md) · [Day 106 ➡](../Day-106-Debugging-gdb-assert-Logging-and-std-source-location/README.md)
