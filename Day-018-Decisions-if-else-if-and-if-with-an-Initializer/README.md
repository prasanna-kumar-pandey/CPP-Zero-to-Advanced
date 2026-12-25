# Day 018 · Decisions: if, else if and if with an Initializer

_Control Flow_

## Forms
```cpp
if (condition) { ... }
if (condition) { ... } else { ... }
if (c1) { ... } else if (c2) { ... } else { ... }
```
- The condition is converted to `bool`: `0`, `0.0`, `nullptr` are false; everything else is true. So `if (x = 5)` compiles (assignment!) — enable warnings, `-Wall` catches it.
- Use braces even for one statement.
- `else` belongs to the nearest `if` (dangling else).

## if with initializer (C++17)
```cpp
if (auto it = stock.find("MCB"); it != stock.end()) { use(it->second); }   // it lives only in the if/else
```

## if constexpr (C++17)
Chooses a branch **at compile time** (used in templates, seen later).

## [[likely]] / [[unlikely]] (C++20)
Hints for the optimiser: `if (error) [[unlikely]] { ... }`.

## Examples

### Example 1: Grade calculator with an else-if ladder  ([`example_1.cpp`](example_1.cpp))

```cpp
// Input: 78.5
#include <iostream>
#include <string>

std::string grade(double p) {
    if (p < 0 || p > 100) return "INVALID";
    if (p >= 90) return "O (Outstanding)";
    else if (p >= 80) return "A+ (Excellent)";
    else if (p >= 70) return "A (Very good)";
    else if (p >= 60) return "B+ (Good)";
    else if (p >= 50) return "B (Above average)";
    else if (p >= 40) return "C (Pass)";
    else return "F (Fail)";
}

int main() {
    double p;
    std::cout << "percentage: ";
    std::cin >> p;
    std::cout << "\ngrade: " << grade(p) << '\n';
    for (double t : {95.0, 81.0, 45.5, 39.9, 120.0}) std::cout << t << " -> " << grade(t) << '\n';
}
```

### Example 2: Nested conditions and guard clauses: classifying a triangle  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <array>
#include <iostream>
#include <string>

std::string classify(double a, double b, double c) {
    if (a <= 0 || b <= 0 || c <= 0) return "invalid: sides must be positive";       // guard clauses first
    if (a + b <= c || a + c <= b || b + c <= a) return "invalid: violates the triangle inequality";
    std::string kind = (a == b && b == c) ? "equilateral" : (a == b || b == c || a == c) ? "isosceles" : "scalene";
    double x = a * a, y = b * b, z = c * c;
    if (x + y == z || x + z == y || y + z == x) kind += ", right-angled";
    else if (x + y < z || x + z < y || y + z < x) kind += ", obtuse";
    else kind += ", acute";
    return kind;
}

int main() {
    std::array<std::array<double, 3>, 6> tests{{{3, 4, 5}, {2, 2, 2}, {5, 5, 8}, {1, 2, 3}, {4, 6, 9}, {-1, 2, 2}}};
    for (const auto& t : tests) std::cout << t[0] << ", " << t[1] << ", " << t[2] << " -> " << classify(t[0], t[1], t[2]) << '\n';
}
```

### Example 3: if with initializer and the assignment-in-condition trap  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, int> stock{{"MCB", 40}, {"RCCB", 0}, {"Fuse", 15}};
    for (std::string item : {"MCB", "RCCB", "Isolator"}) {
        if (auto it = stock.find(item); it == stock.end())
            std::cout << item << ": not in catalogue\n";
        else if (it->second == 0)
            std::cout << item << ": out of stock\n";
        else
            std::cout << item << ": " << it->second << " in stock\n";
        // 'it' does not exist here any more
    }
    int alarms = 0;
    if ((alarms = 3)) std::cout << "double parentheses show the assignment is intended: alarms = " << alarms << '\n';
    // if (alarms = 3)  -> g++ -Wall warns: suggest parentheses around assignment used as truth value
}
```

## Practice

1. Compute income tax with slabs (0% to 4 L, 5% to 8 L, 10% to 12 L, 15% above).
2. Read three numbers and print them in ascending order using only if statements.
3. Use an if-initializer to look up a roll number in a `std::map`.
4. Why does `if (x = 0)` never run its body?

---

[⬅ Day 017](../Day-017-Practice-Day-Small-Programs-with-the-Basics/README.md) · [🏠 Home](../README.md) · [Day 019 ➡](../Day-019-The-switch-Statement-and-fallthrough/README.md)
