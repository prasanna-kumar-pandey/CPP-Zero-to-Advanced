# Day 028 · Default Arguments and Function Overloading

_Functions_

## Default arguments
```cpp
void connect(std::string host, int port = 502, int timeoutMs = 1000);
connect("plc-1");  connect("plc-1", 503);
```
- Defaults go from the **right**; specify them in the **declaration** (header), not again in the definition.

## Overloading
Same name, different parameter lists (number or types). The return type alone is not enough.
Resolution order: exact match → promotion (`char`→`int`, `float`→`double`) → standard conversion (`int`→`double`) → user-defined conversion. Ambiguity is a compile error: `f(int)` and `f(long)` called with a `double`.

`= delete` can forbid a specific overload: `void f(double) = delete;`.

## Examples

### Example 1: Default arguments  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <string>

void logReading(const std::string& meter, double value, const std::string& unit = "kWh", int decimals = 2) {
    std::cout << meter << ": " << std::fixed;
    std::cout.precision(decimals);
    std::cout << value << ' ' << unit << '\n';
}

double emi(double principal, double annualRate = 8.5, int months = 60);

int main() {
    logReading("EM-01", 1520.456);
    logReading("EM-02", 230.12345, "V");
    logReading("EM-03", 49.98765, "Hz", 3);
    std::cout.precision(2);
    std::cout << "EMI default terms: " << emi(500000) << ", 24 months at 10%: " << emi(500000, 10, 24) << '\n';
}

double emi(double p, double annualRate, int months) {      // defaults NOT repeated here
    double r = annualRate / 1200, f = 1;
    for (int i = 0; i < months; ++i) f *= 1 + r;
    return p * r * f / (f - 1);
}
```

### Example 2: Overloaded functions and overload resolution  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <cmath>
#include <iostream>
#include <numbers>
#include <string>

double area(double radius) { return std::numbers::pi * radius * radius; }
int area(int side) { return side * side; }
int area(int length, int width) { return length * width; }
double area(double a, double b, double c) { double s = (a + b + c) / 2; return std::sqrt(s * (s - a) * (s - b) * (s - c)); }

void show(int) { std::cout << "show(int)\n"; }
void show(double) { std::cout << "show(double)\n"; }
void show(const std::string&) { std::cout << "show(const std::string&)\n"; }
void show(char) = delete;                       // forbid characters explicitly

int main() {
    std::cout << area(4) << ' ' << area(4, 6) << ' ' << area(2.0) << ' ' << area(3.0, 4.0, 5.0) << '\n';
    show(5);                 // exact match int
    show(5.0f);              // float -> double promotion
    show("text");            // const char* -> std::string conversion
    show(static_cast<short>(3));   // short -> int promotion
    // show('x');            error: use of deleted function
    // show(5L);             error: ambiguous (long -> int or long -> double)
}
```

### Example 3: A small overloaded formatting toolkit  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <format>
#include <iostream>
#include <string>
#include <vector>

std::string fmt(int x) { return std::to_string(x); }
std::string fmt(double x, int precision = 2) { return std::format("{:.{}f}", x, precision); }
std::string fmt(bool b) { return b ? "yes" : "no"; }
std::string fmt(const std::vector<double>& v) {
    std::string s = "[";
    for (std::size_t i = 0; i < v.size(); ++i) s += (i ? ", " : "") + fmt(v[i], 1);
    return s + "]";
}

int main() {
    std::cout << fmt(42) << " | " << fmt(3.14159) << " | " << fmt(3.14159, 4) << " | " << fmt(true) << " | " << fmt(std::vector{1.25, 2.5, 3.75}) << '\n';
}
```

## Practice

1. Overload `max` for two ints, three ints and a `std::vector<int>`.
2. Write `printBox(width, height = width, ch = '*')`.
3. Why can't you overload functions only by return type?
4. Create an ambiguous call on purpose and read the error.

---

[⬅ Day 027](../Day-027-Parameter-Passing-By-Value-By-Reference-By-const-Reference-and-By-Pointer/README.md) · [🏠 Home](../README.md) · [Day 029 ➡](../Day-029-inline-constexpr-Functions-Static-Locals-and-Storage-Duration/README.md)
