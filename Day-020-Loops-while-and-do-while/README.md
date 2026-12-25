# Day 020 · Loops: while and do-while

_Control Flow_

## while — test first
```cpp
while (condition) { ... }      // 0 or more times
```
Use when the number of repetitions is unknown: digits of a number, reading input, iterating until convergence.

## do-while — run first
```cpp
do { ... } while (condition);  // at least once
```
Menus, "ask until valid", simulations.

## Infinite loops
`while (true) { if (done) break; }` or `for (;;)`. Make sure there's a way out. Note: an infinite loop without side effects is undefined behaviour in C++ (the compiler may remove it).

## Examples

### Example 1: Digit programs: reverse, sum, palindrome and Armstrong numbers  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <cmath>
#include <iostream>
#include <string>

bool isArmstrong(int n) {
    int digits = static_cast<int>(std::to_string(n).size()), sum = 0, t = n;
    while (t > 0) {
        sum += static_cast<int>(std::lround(std::pow(t % 10, digits)));
        t /= 10;
    }
    return sum == n;
}

int main() {
    int n = 12321, rev = 0, digitSum = 0, t = n;
    while (t > 0) {
        int d = t % 10;
        rev = rev * 10 + d;
        digitSum += d;
        t /= 10;
    }
    std::cout << n << ": reversed " << rev << ", digit sum " << digitSum << ", palindrome " << std::boolalpha << (rev == n) << '\n';
    std::cout << "Armstrong numbers below 10000:";
    int k = 1;
    while (k < 10000) {
        if (isArmstrong(k)) std::cout << ' ' << k;
        ++k;
    }
    std::cout << '\n';
}
```

### Example 2: Iterating until convergence: Newton's square root and a cooling capacitor  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <cmath>
#include <format>
#include <iostream>

int main() {
    double n = 10, x = n, prev;
    int it = 0;
    do {
        prev = x;
        x = (x + n / x) / 2;
        ++it;
    } while (std::abs(x - prev) > 1e-12);
    std::cout << std::format("sqrt({}) = {:.12f} after {} iterations\n", n, x, it);

    double v = 400, rc = 2.0, dt = 0.5, t = 0;          // capacitor discharging through a resistor
    while (v > 50) {                                      // until it is safe to touch (< 50 V)
        v -= v / rc * dt;
        t += dt;
    }
    std::cout << std::format("capacitor below 50 V after {:.1f} s (exact: {:.2f} s)\n", t, rc * std::log(400.0 / 50));
}
```

### Example 3: A do-while menu with input checking  ([`example_3.cpp`](example_3.cpp))

```cpp
// Input: 1 230
// Input: 2 15
// Input: 3
// Input: 7
// Input: 0
#include <format>
#include <iostream>

int main() {
    double volts = 0, amps = 0;
    int choice;
    do {
        std::cout << "\n1 set voltage  2 set current  3 show power  0 exit: ";
        if (!(std::cin >> choice)) break;
        switch (choice) {
            case 1: std::cin >> volts; std::cout << "voltage = " << volts << " V"; break;
            case 2: std::cin >> amps; std::cout << "current = " << amps << " A"; break;
            case 3: std::cout << std::format("P = {:.1f} W", volts * amps); break;
            case 0: std::cout << "bye"; break;
            default: std::cout << "invalid choice " << choice;
        }
    } while (choice != 0);
    std::cout << '\n';
}
```

## Practice

1. Count the digits of a `long long` with a while loop.
2. Compute the GCD with Euclid's algorithm.
3. Keep asking for a password until it has at least 8 characters.
4. How many years does it take for Rs 10,000 to double at 7% interest?

---

[⬅ Day 019](../Day-019-The-switch-Statement-and-fallthrough/README.md) · [🏠 Home](../README.md) · [Day 021 ➡](../Day-021-Loops-for-and-Range-Based-for/README.md)
