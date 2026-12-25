# Day 021 · Loops: for and Range-Based for

_Control Flow_

## Classic for
```cpp
for (int i = 0; i < n; ++i) { ... }
for (int i = n - 1; i >= 0; --i) { ... }
for (int i = 0, j = n - 1; i < j; ++i, --j) { ... }
```
Use the right index type: `std::size_t i = 0; i < v.size()` (unsigned), or `int` with `std::ssize(v)` (C++20) to avoid sign-compare warnings. Careful: `for (std::size_t i = n - 1; i >= 0; --i)` never ends!

## Range-based for (C++11)
```cpp
for (int x : v) ...              // copy of each element
for (int& x : v) x *= 2;         // reference: modify the container
for (const auto& s : names) ...  // const reference: no copy, read only (best for big objects)
for (auto [key, value] : map) ...// structured bindings (C++17)
for (int i = 0; auto& x : v) ... // with an initializer (C++20)
```

## Examples

### Example 1: Counting loops, series and accumulating  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <format>
#include <iostream>

int main() {
    for (int i = 1; i <= 10; ++i) std::cout << i << ' ';
    std::cout << '\n';
    for (int i = 50; i >= 0; i -= 10) std::cout << i << ' ';
    std::cout << '\n';
    for (int i = 1; i <= 1024; i *= 2) std::cout << i << ' ';
    std::cout << '\n';

    double pi = 0;
    for (int k = 0; k < 1'000'000; ++k) pi += (k % 2 == 0 ? 4.0 : -4.0) / (2 * k + 1);
    std::cout << std::format("pi from the Leibniz series: {:.6f}\n", pi);

    double e = 1, term = 1;
    for (int k = 1; k <= 15; ++k) { term /= k; e += term; }
    std::cout << std::format("e from 15 terms: {:.12f}\n", e);
}
```

### Example 2: Range-based for: copies, references and structured bindings  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    std::vector<int> marks{72, 88, 95, 61, 79};
    for (int m : marks) m += 5;                       // modifies a copy only
    std::cout << "after copy loop: " << marks[0] << '\n';
    for (int& m : marks) m += 5;                      // modifies the vector
    std::cout << "after reference loop: " << marks[0] << '\n';

    std::vector<std::string> cities{"Kurukshetra", "Ambala", "Karnal"};
    for (const auto& c : cities) std::cout << c << " (" << c.size() << ") ";
    std::cout << '\n';

    std::map<std::string, double> feederLoad{{"F1", 4.2}, {"F2", 3.7}, {"F3", 5.1}};
    for (const auto& [feeder, mw] : feederLoad) std::cout << feeder << '=' << mw << " MW  ";
    std::cout << '\n';

    for (int i = 1; const auto& c : cities) std::cout << i++ << ". " << c << '\n';    // C++20 init-statement
}
```

### Example 3: Index types done right, and a table of three-phase power values  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <cmath>
#include <format>
#include <iostream>
#include <vector>

int main() {
    std::vector<double> pf{0.7, 0.8, 0.9, 1.0};
    for (std::size_t i = 0; i < pf.size(); ++i) std::cout << "pf[" << i << "] = " << pf[i] << '\n';   // unsigned index
    for (int i = static_cast<int>(pf.size()) - 1; i >= 0; --i) std::cout << pf[static_cast<std::size_t>(i)] << ' ';   // counting down safely
    std::cout << "\n\n";

    std::cout << std::format("{:>6} | {:>8} {:>8} {:>8} {:>8}\n", "I (A)", "pf 0.7", "pf 0.8", "pf 0.9", "pf 1.0");
    for (int current = 10; current <= 50; current += 10) {
        std::cout << std::format("{:>6} |", current);
        for (double p : pf) std::cout << std::format(" {:>8.2f}", std::sqrt(3.0) * 415 * current * p / 1000);
        std::cout << "  kW\n";
    }
}
```

## Practice

1. Print the first 20 Fibonacci numbers.
2. Double every element of a vector using a range-for with a reference.
3. Print a map of student → marks with structured bindings.
4. Why does `for (std::size_t i = 10; i >= 0; --i)` never stop?

---

[⬅ Day 020](../Day-020-Loops-while-and-do-while/README.md) · [🏠 Home](../README.md) · [Day 022 ➡](../Day-022-Nested-Loops-break-continue-and-goto/README.md)
