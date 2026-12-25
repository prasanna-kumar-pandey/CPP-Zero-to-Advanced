# Day 010 · Arithmetic Operators, Integer Division and Overflow

_Basics_

## Operators
`+ - * / %`, unary `-` and `+`, increment `++` and decrement `--` (prefix and postfix).
- Integer `/` truncates toward zero: `7 / 2 == 3`, `-7 / 2 == -3`.
- `%` works on integers only; the sign follows the left operand (`-7 % 3 == -1`). Use `std::fmod` for doubles.
- Division by zero for integers is **undefined behaviour** (usually a crash); for doubles it gives `inf` or `nan`.

## Prefix vs postfix
`++i` increments then returns the new value; `i++` returns the old value. For iterators and classes, prefix is (slightly) more efficient — prefer `++i`.

## Avoiding overflow
Widen first (`static_cast<long long>(a) * b`), check before computing, or use the `__builtin_add_overflow` family / C++26 checked arithmetic. Average without overflow: `lo + (hi - lo) / 2` or `std::midpoint` (C++20).

## Examples

### Example 1: All arithmetic operators  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <cmath>
#include <iostream>

int main() {
    int a = 17, b = 5;
    std::cout << a << " + " << b << " = " << a + b << '\n'
              << a << " - " << b << " = " << a - b << '\n'
              << a << " * " << b << " = " << a * b << '\n'
              << a << " / " << b << " = " << a / b << "  (integer division)\n"
              << a << " % " << b << " = " << a % b << "  (remainder)\n"
              << a << " / " << b << ".0 = " << a / static_cast<double>(b) << '\n'
              << "-17 / 5 = " << -17 / 5 << ", -17 % 5 = " << -17 % 5 << '\n'
              << "fmod(17.5, 5) = " << std::fmod(17.5, 5) << '\n';
    int seconds = 7385;
    std::cout << seconds << " s = " << seconds / 3600 << " h " << seconds % 3600 / 60 << " min " << seconds % 60 << " s\n";
}
```

### Example 2: Prefix and postfix increment  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>

int main() {
    int i = 5;
    int a = i++;          // a = 5, i = 6
    int b = ++i;          // i = 7, b = 7
    std::cout << "a=" << a << " b=" << b << " i=" << i << '\n';
    int countdown = 3;
    while (countdown--) std::cout << "tick " << countdown << '\n';    // uses the old value in the test
    std::cout << "after loop countdown = " << countdown << '\n';
    // int bad = i++ + i++;   unsequenced modification: avoid (warned by -Wsequence-point)
}
```

### Example 3: Overflow-safe arithmetic in practice  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>

int main() {
    int units = 2'000'000, ratePaise = 1'500;
    long long bill = static_cast<long long>(units) * ratePaise;     // widen first
    std::cout << "bill in paise: " << bill << '\n';

    int lo = 2'000'000'000, hi = 2'100'000'000;
    std::cout << "midpoint: " << std::midpoint(lo, hi) << " (lo + hi would overflow an int)\n";

    int x = std::numeric_limits<int>::max(), result = 0;
    if (__builtin_add_overflow(x, 1, &result)) std::cout << "x + 1 would overflow: detected safely\n";
    std::uint8_t level = 250;
    level += 10;                                               // unsigned wrap: 4
    std::cout << "uint8_t 250 + 10 = " << +level << " (the unary + prints it as a number)\n";
}
```

## Practice

1. Read a number of days and print it as years, weeks and days.
2. Write a program that swaps two integers without a temporary variable using + and -.
3. Check whether multiplying two `int`s overflows before doing it.
4. Explain why `i = i++;` is a bad idea.

---

[⬅ Day 009](../Day-009-Type-Conversions-and-the-Four-C-Casts/README.md) · [🏠 Home](../README.md) · [Day 011 ➡](../Day-011-Relational-Logical-and-Conditional-Operators/README.md)
