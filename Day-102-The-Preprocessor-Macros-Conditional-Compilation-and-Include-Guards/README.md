# Day 102 · The Preprocessor: Macros, Conditional Compilation and Include Guards

_Advanced C++ and Tooling_

The preprocessor runs **before** the compiler, doing text substitution.
- `#include <x>` (system/standard) vs `#include "x.h"` (project).
- **Include guards** (`#ifndef X_H #define X_H ... #endif`) or `#pragma once`.
- `#define PI 3.14` — object-like; prefer `constexpr` variables.
- Function-like macros `#define SQ(x) ((x) * (x))` — no type checking, double evaluation; prefer `inline`/`constexpr` functions or templates.
- `#`, `##` operators: stringify and paste tokens.
- Conditional compilation: `#if`, `#ifdef`, `#ifndef`, `#elif`, `#else`, `#endif`, `#if defined(_WIN32)`, `#ifdef NDEBUG`.
- Predefined: `__FILE__`, `__LINE__`, `__func__`, `__DATE__`, `__cplusplus`, `__has_include(<x>)`.
- Define from the command line: `g++ -DDEBUG_LEVEL=2`. See the result with `g++ -E file.cpp`.
- `#error "message"` stops compilation.

## Examples

### Example 1: Macros vs constexpr, the double-evaluation trap and # / ##  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>

#define SQUARE_BAD(x) x * x
#define SQUARE(x) ((x) * (x))
#define STRINGIFY(x) #x
#define SHOW(expr) std::cout << #expr << " = " << (expr) << '\n'
#define MAKE_GETTER(name) int get_##name() { return name; }

constexpr int square(int x) { return x * x; }       // the modern replacement: typed, evaluated once

int voltage = 230, current = 12;
MAKE_GETTER(voltage)                                // creates get_voltage()
MAKE_GETTER(current)

int main() {
    std::cout << "SQUARE_BAD(2 + 3) = " << SQUARE_BAD(2 + 3) << " (expands to 2 + 3 * 2 + 3)\n";
    std::cout << "SQUARE(2 + 3) = " << SQUARE(2 + 3) << ", square(2 + 3) = " << square(2 + 3) << '\n';
    // int i = 3; SQUARE(i++);  expands to ((i++) * (i++)): i changes twice in one expression -> undefined behaviour
    int i = 3;
    int sq = square(i++);                           // the function receives the value once
    std::cout << "square(i++) with the function is safe: " << sq << ", i is now " << i << '\n';
    std::cout << STRINGIFY(hello world) << '\n';
    SHOW(voltage * current);
    SHOW(get_voltage() + get_current());
}
```

### Example 2: Conditional compilation, predefined macros and platform checks  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>

#ifndef DEBUG_LEVEL
#define DEBUG_LEVEL 1                                // can be overridden: g++ -DDEBUG_LEVEL=2
#endif

#if DEBUG_LEVEL >= 2
#define LOG(msg) std::cout << "[" << __FILE__ << ":" << __LINE__ << " " << __func__ << "] " << msg << '\n'
#elif DEBUG_LEVEL == 1
#define LOG(msg) std::cout << "[log] " << msg << '\n'
#else
#define LOG(msg) ((void)0)
#endif

int main() {
    LOG("controller starting");
#if defined(_WIN32)
    std::cout << "built for Windows\n";
#elif defined(__linux__)
    std::cout << "built for Linux\n";
#elif defined(__APPLE__)
    std::cout << "built for macOS\n";
#endif
    std::cout << "C++ standard: " << __cplusplus << (__cplusplus >= 202002L ? " (C++20 or later)" : "") << '\n';
#if __has_include(<format>)
    std::cout << "<format> is available\n";
#endif
#ifdef NDEBUG
    std::cout << "release build: assert() is disabled\n";
#else
    std::cout << "debug build: assert() is active\n";
#endif
    LOG("done");
}
```

### Example 3: X-macros: one list that generates an enum, names and a table  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>

#define FAULT_LIST(X)            \
    X(OverVoltage, 101, "voltage above 253 V") \
    X(UnderVoltage, 102, "voltage below 207 V") \
    X(OverCurrent, 201, "current above rating") \
    X(EarthFault, 301, "leakage to earth")

enum class Fault {
#define AS_ENUM(name, code, text) name,
    FAULT_LIST(AS_ENUM)
#undef AS_ENUM
};

struct FaultInfo { const char* name; int code; const char* text; };
constexpr FaultInfo faultTable[] = {
#define AS_ROW(name, code, text) {#name, code, text},
    FAULT_LIST(AS_ROW)
#undef AS_ROW
};

int main() {
    for (const auto& f : faultTable) std::cout << f.code << "  " << f.name << " - " << f.text << '\n';
    Fault f = Fault::OverCurrent;
    std::cout << "lookup by enum: " << faultTable[static_cast<int>(f)].text << '\n';
}
```

## Practice

1. Write an `ASSERT_MSG(cond, msg)` macro that prints file and line on failure.
2. Show the output of `g++ -E` for a file using `SQUARE`.
3. Use `#ifdef` to compile a "simulation" version and a "hardware" version of a sensor read.
4. Replace three macros in a C-style program with `constexpr`, `inline` functions and templates.

---

[⬅ Day 101](../Day-101-Building-a-Thread-Pool-and-Parallel-Algorithms/README.md) · [🏠 Home](../README.md) · [Day 103 ➡](../Day-103-Low-Level-C-Unions-Bit-Fields-volatile-Placement-new-and-Alignment/README.md)
