# Day 032 · Header Files and Multi-File Programs

_Functions_

## Splitting a program
- **header** `meter.h`: class/function **declarations**, inline functions, templates, constants. Protected by `#pragma once` (or include guards `#ifndef METER_H ... #endif`).
- **source** `meter.cpp`: definitions. Includes its own header first.
- **main.cpp**: includes the headers it uses.
Compile all sources: `g++ main.cpp meter.cpp billing.cpp -o app` (or a Makefile/CMake).

## Rules
- Never `using namespace` in a header.
- Include what you use; forward-declare (`class Meter;`) when a pointer/reference is enough — faster builds.
- `<angle>` for system headers, `"quotes"` for your own.
- C++20 **modules** (`export module grid;` / `import grid;`) will replace headers; compiler support is still improving.

## Examples

### The header with declarations  ([`meter.h`](meter.h))

```cpp
#pragma once
#include <string>
#include <vector>

namespace grid {

struct Reading {
    std::string meterId;
    double kwh;
};

double totalEnergy(const std::vector<Reading>& readings);
double peak(const std::vector<Reading>& readings);
std::string summary(const std::vector<Reading>& readings);

inline double kwhToMj(double kwh) { return kwh * 3.6; }    // small inline helper may live in the header

}  // namespace grid
```

### The implementation  ([`meter.cpp`](meter.cpp))

```cpp
#include "meter.h"

#include <algorithm>
#include <format>

namespace grid {

double totalEnergy(const std::vector<Reading>& readings) {
    double sum = 0;
    for (const auto& r : readings) sum += r.kwh;
    return sum;
}

double peak(const std::vector<Reading>& readings) {
    double best = 0;
    for (const auto& r : readings) best = std::max(best, r.kwh);
    return best;
}

std::string summary(const std::vector<Reading>& readings) {
    return std::format("{} meters, total {:.1f} kWh ({:.1f} MJ), peak {:.1f} kWh",
                       readings.size(), totalEnergy(readings), kwhToMj(totalEnergy(readings)), peak(readings));
}

}  // namespace grid
```

### A second module for billing  ([`billing.h`](billing.h))

```cpp
#pragma once
#include <vector>
#include "meter.h"

namespace billing {
double billFor(double kwh);
double totalBilling(const std::vector<grid::Reading>& readings);
}
```

### Billing implementation  ([`billing.cpp`](billing.cpp))

```cpp
#include "billing.h"

namespace billing {

double billFor(double kwh) { return kwh <= 100 ? kwh * 3 : 300 + (kwh - 100) * 6.5; }

double totalBilling(const std::vector<grid::Reading>& readings) {
    double sum = 0;
    for (const auto& r : readings) sum += billFor(r.kwh);
    return sum;
}

}  // namespace billing
```

### The main program using both modules  ([`main.cpp`](main.cpp))

```cpp
// Compile: g++ main.cpp meter.cpp billing.cpp -o app
#include <iostream>
#include "billing.h"
#include "meter.h"

int main() {
    std::vector<grid::Reading> readings{{"EM-01", 85.5}, {"EM-02", 240.0}, {"EM-03", 132.25}};
    std::cout << grid::summary(readings) << '\n';
    for (const auto& r : readings) std::cout << "  " << r.meterId << " -> Rs " << billing::billFor(r.kwh) << '\n';
    std::cout << "total billing Rs " << billing::totalBilling(readings) << '\n';
}
```

## Practice

1. Move your geometry functions into `geometry.h` / `geometry.cpp`.
2. Replace `#pragma once` with classic include guards.
3. Write a Makefile that builds the three-file example.
4. What error appears if you define a non-inline function in a header included by two `.cpp` files?

---

[⬅ Day 031](../Day-031-Lambdas-Anonymous-Functions/README.md) · [🏠 Home](../README.md) · [Day 033 ➡](../Day-033-C-Style-Arrays-and-std-array/README.md)
