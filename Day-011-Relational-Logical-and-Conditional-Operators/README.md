# Day 011 · Relational, Logical and Conditional Operators

_Basics_

## Relational
`== != < > <= >=` give `bool`. C++20 adds the **three-way comparison** `a <=> b` (spaceship), returning less/equal/greater.

## Logical
`&&` (and), `||` (or), `!` (not) with **short-circuit evaluation**: in `p != nullptr && p->ok()`, the right side runs only if the left is true.

## Conditional (ternary)
`condition ? valueIfTrue : valueIfFalse` — an expression, can be nested (keep it readable).

## Comparing floating point
Never use `==` on computed doubles; compare with a tolerance: `std::abs(a - b) < 1e-9` (or a relative tolerance for large values).

## Examples

### Example 1: Comparisons, logical operators and short-circuiting  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>

bool checkSensor(int id) {
    std::cout << "  (checking sensor " << id << ")\n";
    return id % 2 == 0;
}

int main() {
    double v = 247.5, f = 50.02;
    bool voltageOk = v >= 207 && v <= 253;
    bool frequencyOk = !(f < 49.5 || f > 50.5);
    std::cout << std::boolalpha << "voltage ok: " << voltageOk << ", frequency ok: " << frequencyOk << '\n';

    std::cout << "false && checkSensor(2):\n" << (false && checkSensor(2)) << '\n';   // right side never runs
    std::cout << "true  || checkSensor(4):\n" << (true || checkSensor(4)) << '\n';
    std::cout << "true  && checkSensor(3):\n" << (true && checkSensor(3)) << '\n';
}
```

### Example 2: The ternary operator and the spaceship operator  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <compare>
#include <iostream>
#include <string>

int main() {
    int marks = 67;
    std::string result = marks >= 40 ? "pass" : "fail";
    std::string grade = marks >= 90 ? "O" : marks >= 75 ? "A" : marks >= 60 ? "B" : "C";
    std::cout << marks << " -> " << result << ", grade " << grade << '\n';

    auto cmp = 3 <=> 5;
    std::cout << "3 <=> 5 is " << (cmp < 0 ? "less" : cmp > 0 ? "greater" : "equal") << '\n';
    std::string a = "apple", b = "banana";
    auto sc = a <=> b;
    std::cout << "\"apple\" <=> \"banana\" is " << (sc < 0 ? "less" : "not less") << '\n';
}
```

### Example 3: Comparing floating-point numbers safely  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <algorithm>
#include <cmath>
#include <iostream>

bool nearlyEqual(double a, double b, double relTol = 1e-9, double absTol = 1e-12) {
    return std::abs(a - b) <= std::max(relTol * std::max(std::abs(a), std::abs(b)), absTol);
}

int main() {
    double x = 0.1 + 0.2;
    std::cout << std::boolalpha;
    std::cout << "0.1 + 0.2 == 0.3          : " << (x == 0.3) << '\n';
    std::cout << "nearlyEqual(0.1 + 0.2, 0.3): " << nearlyEqual(x, 0.3) << '\n';
    double big1 = 1e15 + 0.1, big2 = 1e15 + 0.2;
    std::cout << "relative tolerance on 1e15 values: " << nearlyEqual(big1, big2) << '\n';
    std::cout << "sqrt(2)^2 == 2? " << (std::sqrt(2.0) * std::sqrt(2.0) == 2.0) << ", nearly? " << nearlyEqual(std::sqrt(2.0) * std::sqrt(2.0), 2.0) << '\n';
}
```

## Practice

1. Check whether a year is a leap year with one boolean expression.
2. Use the ternary operator to print the larger of three numbers.
3. Write a condition that is true when a character is a letter or a digit.
4. Why does short-circuiting matter for `ptr != nullptr && ptr->value > 0`?

---

[⬅ Day 010](../Day-010-Arithmetic-Operators-Integer-Division-and-Overflow/README.md) · [🏠 Home](../README.md) · [Day 012 ➡](../Day-012-Bitwise-and-Shift-Operators/README.md)
