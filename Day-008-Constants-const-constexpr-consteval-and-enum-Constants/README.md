# Day 008 · Constants: const, constexpr, consteval and enum Constants

_Basics_

## const
A variable that cannot change after initialization: `const double pi = 3.14159;`. Can be initialized at run time (`const int n = readInt();`).

## constexpr (C++11/14/17/20)
Must be computable **at compile time**; usable as array sizes, template arguments, `static_assert`:
```cpp
constexpr int kBufferSize = 256;
constexpr double square(double x) { return x * x; }   // may run at compile time
static_assert(square(3) == 9);
```

## consteval and constinit (C++20)
- `consteval` function: **must** run at compile time.
- `constinit` variable: initialized at compile time (but may change later).

## Avoid #define for constants
`#define PI 3.14` has no type and no scope. Prefer `constexpr`. Standard constants: `std::numbers::pi`, `e`, `sqrt2` in `<numbers>` (C++20).

## Examples

### Example 1: const vs constexpr  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <array>
#include <iostream>
#include <numbers>

constexpr int kPhases = 3;
constexpr double kNominal = 230.0;

constexpr double lineVoltage(double phaseVoltage) { return phaseVoltage * 1.7320508075688772; }

int main() {
    const int fromUser = 7;                        // const: may be set at run time
    constexpr double vLine = lineVoltage(kNominal); // computed by the compiler
    static_assert(kPhases == 3, "three-phase system expected");
    std::array<double, kPhases> currents{12.5, 11.8, 13.1};   // constexpr can size an array
    std::cout << "V line = " << vLine << " V, phases " << currents.size() << ", user value " << fromUser << '\n';
    std::cout << "pi from <numbers>: " << std::numbers::pi << ", e: " << std::numbers::e << '\n';
    // kNominal = 240;   error: assignment of read-only variable
}
```

### Example 2: Compile-time computation with constexpr and consteval  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>

constexpr long long factorial(int n) { return n <= 1 ? 1 : n * factorial(n - 1); }

consteval int bitsNeeded(unsigned long long maxValue) {     // C++20: must run at compile time
    int bits = 0;
    while (maxValue > 0) { maxValue >>= 1; ++bits; }
    return bits;
}

constexpr bool isPrime(int n) {
    if (n < 2) return false;
    for (int d = 2; d * d <= n; ++d) if (n % d == 0) return false;
    return true;
}

int main() {
    constexpr long long f20 = factorial(20);
    static_assert(f20 == 2432902008176640000LL);
    static_assert(isPrime(97) && !isPrime(91));
    constexpr int adcBits = bitsNeeded(4095);
    std::cout << "20! = " << f20 << " (computed while compiling)\n";
    std::cout << "bits for values up to 4095: " << adcBits << '\n';
    int runtime = 12;
    std::cout << "factorial at run time too: " << factorial(runtime) << '\n';
}
```

### Example 3: Why constexpr beats #define  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>

#define SQUARE_MACRO(x) x * x            // no type, no parentheses: a classic bug
#define MAX_LOAD 50                       // no scope, no type

constexpr int square(int x) { return x * x; }
constexpr int kMaxLoad = 50;

int main() {
    std::cout << "SQUARE_MACRO(2 + 3) = " << SQUARE_MACRO(2 + 3) << "  (expands to 2 + 3 * 2 + 3)\n";
    std::cout << "square(2 + 3)       = " << square(2 + 3) << '\n';
    std::cout << "MAX_LOAD " << MAX_LOAD << " vs kMaxLoad " << kMaxLoad << " (the second has a type and can be scoped)\n";
}
```

## Practice

1. Write a `constexpr` function that converts Celsius to Fahrenheit and check it with `static_assert`.
2. Make a `consteval` function that returns the number of seconds in a day.
3. Replace every `#define` constant in an old program with `constexpr`.
4. What is the difference between `const` and `constexpr`?

---

[⬅ Day 007](../Day-007-Fundamental-Data-Types-and-Their-Limits/README.md) · [🏠 Home](../README.md) · [Day 009 ➡](../Day-009-Type-Conversions-and-the-Four-C-Casts/README.md)
