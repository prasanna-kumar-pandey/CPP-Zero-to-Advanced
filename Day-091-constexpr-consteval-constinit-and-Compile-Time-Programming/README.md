# Day 091 · constexpr, consteval, constinit and Compile-Time Programming

_Modern C++ Features_

- `constexpr` functions can run at compile time **or** run time; since C++20 they may contain loops, `std::vector`/`std::string` used locally, `try`, virtual calls.
- `consteval` (C++20): **must** run at compile time (immediate function).
- `constinit` (C++20): a static/global variable initialised at compile time (avoids the static initialisation order problem) but still mutable.
- `if consteval` (C++23) / `std::is_constant_evaluated()` (C++20): choose a different path at compile time.
- Lookup tables built at compile time cost nothing at run time — ideal for embedded code (sine tables, CRC tables).
- `static_assert(cond, "msg")` tests compile-time facts.

## Examples

### Example 1: A compile-time lookup table: a CRC-8 table and a sine table  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <array>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <numbers>

constexpr std::array<std::uint8_t, 256> makeCrc8Table() {
    std::array<std::uint8_t, 256> t{};
    for (int i = 0; i < 256; ++i) {
        std::uint8_t c = static_cast<std::uint8_t>(i);
        for (int b = 0; b < 8; ++b) c = static_cast<std::uint8_t>((c & 0x80) ? (c << 1) ^ 0x07 : c << 1);
        t[static_cast<std::size_t>(i)] = c;
    }
    return t;
}
constexpr auto crcTable = makeCrc8Table();                       // computed by the compiler

constexpr std::uint8_t crc8(const char* s) {
    std::uint8_t crc = 0;
    for (; *s; ++s) crc = crcTable[crc ^ static_cast<std::uint8_t>(*s)];
    return crc;
}

constexpr double taylorSin(double x) {                            // std::sin is not constexpr in C++20
    double term = x, sum = x;
    for (int n = 1; n < 10; ++n) { term *= -x * x / ((2 * n) * (2 * n + 1)); sum += term; }
    return sum;
}

int main() {
    static_assert(crc8("123456789") == 0xF4, "CRC-8 check value");
    constexpr auto c = crc8("V=230;I=12");
    std::cout << "crc of the frame: 0x" << std::hex << static_cast<int>(c) << std::dec << '\n';
    constexpr std::array<double, 5> sines{taylorSin(0), taylorSin(std::numbers::pi / 6), taylorSin(std::numbers::pi / 4), taylorSin(std::numbers::pi / 3), taylorSin(std::numbers::pi / 2)};
    for (double s : sines) std::cout << s << ' ';
    std::cout << "\nmatches std::sin(pi/6): " << std::boolalpha << (std::abs(sines[1] - std::sin(std::numbers::pi / 6)) < 1e-12) << '\n';
}
```

### Example 2: constexpr vs consteval vs constinit  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <type_traits>

constexpr int square(int x) { return x * x; }              // compile time or run time
consteval int cube(int x) { return x * x * x; }            // compile time only

constexpr int pick(int x) {
    if (std::is_constant_evaluated()) return x * 10;        // when the compiler runs it
    return x;                                               // when it runs at run time
}

constinit int counter = square(4);                          // initialised at compile time, still mutable

int main() {
    int n = 5;
    constexpr int a = square(12);                           // compile time
    int b = square(n);                                      // run time: fine for constexpr
    constexpr int c = cube(3);
    // int d = cube(n);                                     // error: n is not a constant
    counter += 1;
    constexpr int p1 = pick(3);
    int p2 = pick(n);
    std::cout << a << ' ' << b << ' ' << c << ' ' << counter << " | pick: " << p1 << " at compile time, " << p2 << " at run time\n";
}
```

### Example 3: constexpr classes and compile-time string processing  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <array>
#include <iostream>
#include <string_view>

struct Resistor {
    double ohms;
    constexpr Resistor operator+(Resistor o) const { return {ohms + o.ohms}; }       // series
    constexpr Resistor operator|(Resistor o) const { return {ohms * o.ohms / (ohms + o.ohms)}; }   // parallel
};

constexpr std::size_t countVowels(std::string_view s) {
    std::size_t n = 0;
    for (char c : s) n += std::string_view("aeiouAEIOU").find(c) != std::string_view::npos;
    return n;
}

constexpr int parseInt(std::string_view s) {
    int v = 0;
    for (char c : s) v = v * 10 + (c - '0');
    return v;
}

int main() {
    constexpr Resistor r1{100}, r2{220}, r3{330};
    constexpr Resistor network = r1 + (r2 | r3);
    static_assert(network.ohms > 231 && network.ohms < 233);
    std::cout << "100 + (220 || 330) = " << network.ohms << " ohm (checked at compile time)\n";
    static_assert(countVowels("Kurukshetra") == 4);
    constexpr int baud = parseInt("115200");
    std::array<char, baud / 10000> buffer{};                 // size from a parsed string
    std::cout << "buffer size " << buffer.size() << '\n';
}
```

## Practice

1. Build a constexpr table of the first 20 primes.
2. Write a `consteval` function that converts a hex string literal to an integer.
3. Make a `constexpr Vector2D` class and `static_assert` its dot product.
4. What problem does `constinit` solve?

---

[⬅ Day 090](../Day-090-The-random-Library/README.md) · [🏠 Home](../README.md) · [Day 092 ➡](../Day-092-Attributes-std-format-span-and-string-view-Revisited/README.md)
