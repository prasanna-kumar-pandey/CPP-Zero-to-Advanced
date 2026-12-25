# Day 013 · Assignment Operators, Precedence and Evaluation Order

_Basics_

## Compound assignment
`+= -= *= /= %= &= |= ^= <<= >>=`: `x += 5` means `x = x + 5` (but `x` is evaluated once).

## Precedence (high to low, selection)
| Level | Operators |
|-------|-----------|
| 1 | `::` |
| 2 | `a++ a-- f() a[] . ->` |
| 3 | `++a --a + - ! ~ (type) * & sizeof new delete` |
| 4 | `.* ->*` |
| 5 | `* / %` |
| 6 | `+ -` |
| 7 | `<< >>` |
| 8 | `<=>` |
| 9 | `< <= > >=` |
| 10 | `== !=` |
| 11–13 | `&` then `^` then `|` |
| 14–15 | `&&` then `||` |
| 16 | `?: = += …` (right to left) |
| 17 | `,` |
Classic trap: `x & 1 == 0` means `x & (1 == 0)`. **When in doubt, use parentheses.**

## Order of evaluation
In `f(a(), b())` the order of `a()` and `b()` is unspecified. C++17 fixed the order for `<<`, `=`, `[]` and member calls (left to right / right side first for assignment), but don't write code that depends on subtle ordering.

## Examples

### Example 1: Compound assignment operators  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>

int main() {
    double balance = 10'000;
    balance += 2'500;     std::cout << "deposit   -> " << balance << '\n';
    balance -= 1'200;     std::cout << "withdraw  -> " << balance << '\n';
    balance *= 1.07;      std::cout << "interest  -> " << balance << '\n';
    balance /= 2;         std::cout << "split     -> " << balance << '\n';
    int bits = 0b0001;
    bits <<= 3;           std::cout << "<<= 3     -> " << bits << '\n';
    bits |= 0b0011;       std::cout << "|= 0b0011 -> " << bits << '\n';
    int n = 47;
    n %= 10;              std::cout << "47 %= 10  -> " << n << '\n';
}
```

### Example 2: Precedence traps and how parentheses fix them  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>

int main() {
    int x = 6;
    std::cout << std::boolalpha;
    std::cout << "x & 1 == 0   -> " << (x & (1 == 0)) << "  (== binds tighter than &)\n";
    std::cout << "(x & 1) == 0 -> " << ((x & 1) == 0) << "  (what we meant: x is even)\n";
    std::cout << "2 + 3 * 4    -> " << 2 + 3 * 4 << ", (2 + 3) * 4 -> " << (2 + 3) * 4 << '\n';
    std::cout << "1 << 2 + 1   -> " << (1 << (2 + 1)) << "  (+ before <<)\n";
    int a = 5, b = 10;
    int max = a > b ? a : b;
    std::cout << "ternary max  -> " << max << ", -2 * -3 = " << -2 * -3 << ", !0 + 1 = " << !0 + 1 << '\n';
    int c, d;
    c = d = 7;                                   // assignment is right-associative
    std::cout << "c = d = 7    -> " << c << ' ' << d << '\n';
}
```

### Example 3: Evaluation order: what C++17 guarantees and what it does not  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <string>

std::string order;                      // records the order in which next() is called
int step = 0;

int next(const std::string& who) {
    order += who + " ";
    return ++step;
}

int combine(int a, int b) { return a * 10 + b; }

int main() {
    std::cout << next("first") << ' ' << next("second") << '\n';      // C++17: operands of << left to right
    std::cout << "  order: " << order << "(guaranteed)\n";
    order.clear();
    step = 0;
    int r = combine(next("A"), next("B"));                               // function arguments: unspecified order
    std::cout << "combine(next(A), next(B)) = " << r << ", order: " << order << "(may differ between compilers!)\n";
    order.clear();
    int a = next("left");                                                // separate statements: always in order
    int b = next("right");
    std::cout << "separate statements -> " << a << ", " << b << ", order: " << order << '\n';
}
```

## Practice

1. Evaluate by hand: `10 - 2 * 3 + 8 / 4 % 3`. Check with a program.
2. Add parentheses to `a + b << 2 & c` to show how it is parsed.
3. Rewrite a long expression using intermediate named variables.
4. Why should code never depend on the evaluation order of function arguments?

---

[⬅ Day 012](../Day-012-Bitwise-and-Shift-Operators/README.md) · [🏠 Home](../README.md) · [Day 014 ➡](../Day-014-Input-with-cin-getline-and-Input-Validation/README.md)
