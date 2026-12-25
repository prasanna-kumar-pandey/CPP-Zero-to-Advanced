# Day 063 · Function Templates and Argument Deduction

_Templates and Generic Programming_

## Write once, use with many types
```cpp
template <typename T>
T maxOf(T a, T b) { return a > b ? a : b; }
maxOf(3, 7);          // T = int (deduced)
maxOf(2.5, 1.5);      // T = double
maxOf<double>(3, 4.5);   // explicit: both become double
```
- The compiler **instantiates** a separate function for each type used (at compile time → no run-time cost, but larger binaries and longer builds).
- Templates must be visible where used: define them in **headers**.
- Deduction needs the same type for the same parameter: `maxOf(3, 4.5)` fails (int vs double) — use two type parameters or explicit arguments.
- **Abbreviated templates** (C++20): `auto maxOf(auto a, auto b)`.
- Templates and overloads mix: a non-template exact match wins.

## Examples

### Example 1: Generic functions: max, swap, sum and print  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <string>
#include <vector>

template <typename T>
T maxOf(T a, T b) { return a > b ? a : b; }

template <typename T>
void swapValues(T& a, T& b) { T t = a; a = b; b = t; }

template <typename Container>
auto sum(const Container& c) {
    typename Container::value_type total{};               // the element type of any standard container
    for (const auto& x : c) total += x;
    return total;
}

void printAll(const auto& c) {                           // C++20 abbreviated template
    for (const auto& x : c) std::cout << x << ' ';
    std::cout << '\n';
}

int main() {
    std::cout << maxOf(3, 7) << ' ' << maxOf(2.5, 1.5) << ' ' << maxOf<std::string>("apple", "banana") << ' ' << maxOf<double>(3, 4.5) << '\n';
    std::string a = "R", b = "Y";
    swapValues(a, b);
    std::cout << a << b << '\n';
    std::vector<double> v{230.5, 231.0, 229.5};
    std::vector<std::string> words{"micro", "-", "grid"};
    std::cout << sum(v) << " | " << sum(words) << '\n';
    printAll(v);
    printAll(std::vector<int>{1, 2, 3});
}
```

### Example 2: Several type parameters, return type deduction and overloading with templates  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <string>
#include <type_traits>

template <typename A, typename B>
auto add(A a, B b) { return a + b; }                     // return type = whatever a + b gives

template <typename T>
std::string describe(const T&) { return "generic value"; }
std::string describe(int) { return "an int (non-template overload wins)"; }
template <typename T>
std::string describe(T* p) { return p ? "a pointer to something" : "a null pointer"; }

int main() {
    auto r = add(3, 4.5);
    std::cout << r << " is double? " << std::boolalpha << std::is_same_v<decltype(r), double> << '\n';
    std::cout << add(std::string("kilo"), "watt") << '\n';
    int x = 5;
    std::cout << describe(2.5) << " | " << describe(42) << " | " << describe(&x) << '\n';
}
```

### Example 3: A generic statistics toolkit for any numeric container  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <array>
#include <cmath>
#include <iostream>
#include <list>
#include <vector>

template <typename Range>
double mean(const Range& r) {
    double s = 0;
    std::size_t n = 0;
    for (const auto& x : r) { s += static_cast<double>(x); ++n; }
    return n ? s / static_cast<double>(n) : 0;
}

template <typename Range>
double stdDev(const Range& r) {
    double m = mean(r), s = 0;
    std::size_t n = 0;
    for (const auto& x : r) { s += (static_cast<double>(x) - m) * (static_cast<double>(x) - m); ++n; }
    return n ? std::sqrt(s / static_cast<double>(n)) : 0;
}

int main() {
    std::vector<double> volts{229.5, 231.0, 230.2, 228.7, 232.1};
    std::array<int, 5> marks{72, 88, 95, 61, 79};
    std::list<float> freq{49.98f, 50.01f, 50.03f};
    std::cout << "volts mean " << mean(volts) << " sd " << stdDev(volts) << '\n';
    std::cout << "marks mean " << mean(marks) << " sd " << stdDev(marks) << '\n';
    std::cout << "freq  mean " << mean(freq) << " sd " << stdDev(freq) << '\n';
}
```

## Practice

1. Write `template <typename T> T clampValue(T x, T lo, T hi)`.
2. Write a generic `countIf(container, predicate)`.
3. What error appears for `maxOf(3, 4.5)`? Fix it in two ways.
4. Why are templates usually defined in header files?

---

[⬅ Day 062](../Day-062-OOP-Practice-Day-A-Smart-Home-Energy-Manager/README.md) · [🏠 Home](../README.md) · [Day 064 ➡](../Day-064-Class-Templates-CTAD-and-Member-Templates/README.md)
