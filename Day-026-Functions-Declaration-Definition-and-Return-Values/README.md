# Day 026 · Functions: Declaration, Definition and Return Values

_Functions_

## Anatomy
```cpp
double area(double radius);              // declaration (prototype): name, parameters, return type

double area(double radius) {             // definition
    return 3.14159 * radius * radius;
}
```
- A function must be **declared before use** (C++ compiles top to bottom). Prototypes let `main` come first.
- `void` functions return nothing; `return;` exits early.
- Missing `return` in a non-void function is undefined behaviour (`-Wreturn-type` warns).
- **Trailing return type**: `auto area(double r) -> double`.
- **Return type deduction**: `auto twice(int x) { return 2 * x; }` (C++14).
- `[[nodiscard]]` warns if the caller ignores the result.

## Why functions?
Reuse, readability, testing, one job per function. Keep them short.

## Examples

### Example 1: Functions with prototypes, early return and nodiscard  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <cctype>
#include <iostream>
#include <string>

bool isPrime(int n);                        // prototypes: definitions come after main
double celsiusToFahrenheit(double c);
[[nodiscard]] std::string initials(const std::string& full);
void printLine(int width, char ch = '=');

int main() {
    printLine(30);
    std::cout << "isPrime(97) = " << isPrime(97) << ", isPrime(91) = " << isPrime(91) << '\n';
    std::cout << "37 C = " << celsiusToFahrenheit(37) << " F\n";
    std::cout << "initials: " << initials("prasanna kumar pandey") << '\n';
    printLine(30, '-');
}

bool isPrime(int n) {
    if (n < 2) return false;                 // early return
    for (int d = 2; d * d <= n; ++d)
        if (n % d == 0) return false;
    return true;
}

double celsiusToFahrenheit(double c) { return c * 9 / 5 + 32; }

std::string initials(const std::string& full) {
    std::string out;
    bool start = true;
    for (char ch : full) {
        if (ch == ' ') { start = true; continue; }
        if (start) out += static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        start = false;
    }
    return out;
}

void printLine(int width, char ch) { std::cout << std::string(static_cast<std::size_t>(width), ch) << '\n'; }
```

### Example 2: Returning several values: struct, pair, tuple and structured bindings  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <algorithm>
#include <cmath>
#include <iostream>
#include <tuple>
#include <utility>
#include <vector>

struct Stats { double min, max, mean, stdDev; };

Stats stats(const std::vector<double>& x) {
    Stats s{x[0], x[0], 0, 0};
    double sumSq = 0;
    for (double v : x) { s.min = std::min(s.min, v); s.max = std::max(s.max, v); s.mean += v; sumSq += v * v; }
    s.mean /= static_cast<double>(x.size());
    s.stdDev = std::sqrt(sumSq / static_cast<double>(x.size()) - s.mean * s.mean);
    return s;
}

std::pair<int, int> divide(int a, int b) { return {a / b, a % b}; }

std::tuple<double, double, double> powers(double v, double i, double pf) {
    double s = v * i;
    return {s * pf, s * std::sin(std::acos(pf)), s};
}

int main() {
    auto [mn, mx, mean, sd] = stats({229.5, 231.0, 230.2, 228.7, 232.1});
    std::cout << "min " << mn << " max " << mx << " mean " << mean << " sd " << sd << '\n';
    auto [q, r] = divide(47, 5);
    std::cout << "47 / 5 -> " << q << " remainder " << r << '\n';
    auto [p, reactive, apparent] = powers(230, 10, 0.8);
    std::cout << "P " << p << " W, Q " << reactive << " VAR, S " << apparent << " VA\n";
}
```

### Example 3: auto return types, trailing return types and functions calling functions  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>

auto square(double x) { return x * x; }                       // deduced: double
auto cube(double x) -> double { return x * square(x); }       // trailing return type

double energyKwh(double watts, double hours) { return watts * hours / 1000; }
double monthlyBill(double units) { return units <= 100 ? units * 3 : 300 + (units - 100) * 6.5; }
double applianceBill(double watts, double hoursPerDay) { return monthlyBill(energyKwh(watts, hoursPerDay) * 30); }

int main() {
    std::cout << "square(1.5) = " << square(1.5) << ", cube(2) = " << cube(2) << '\n';
    std::cout << "AC 1.5 kW for 6 h/day alone costs Rs " << applianceBill(1500, 6) << " per month\n";
}
```

## Practice

1. Write `bool isLeap(int year)` and print all leap years from 1900 to 2100.
2. Write a function returning the roots of a quadratic as a struct.
3. Mark a function `[[nodiscard]]` and ignore its result. What does the compiler say?
4. Write `maxOfThree` using a `maxOfTwo` function.

---

[⬅ Day 025](../Day-025-Practice-Day-Loop-Based-Games-and-Simulations/README.md) · [🏠 Home](../README.md) · [Day 027 ➡](../Day-027-Parameter-Passing-By-Value-By-Reference-By-const-Reference-and-By-Pointer/README.md)
