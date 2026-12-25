# Day 009 · Type Conversions and the Four C++ Casts

_Basics_

## Implicit conversions
- **Promotion**: `char`/`short` → `int`, `float` → `double` in expressions.
- **Arithmetic conversion**: in `int + double`, the int becomes double.
- **Narrowing** (`double` → `int`, `long` → `int`): may lose data; braces forbid it.
- **Signed/unsigned mixing**: `-1 < 2u` is **false** (−1 becomes a huge unsigned)! Compilers warn with `-Wsign-compare`.

## Explicit casts (prefer these to C-style `(int)x`)
| Cast | Use |
|------|-----|
| `static_cast<T>(x)` | normal conversions: double→int, int→enum, up/down a class hierarchy (unchecked) |
| `dynamic_cast<T>(p)` | safe downcast of polymorphic classes (checked at run time) |
| `const_cast<T>(x)` | add/remove `const` (rarely needed) |
| `reinterpret_cast<T>(p)` | reinterpret bits/pointers (low-level, dangerous) |
C++20 also has `std::bit_cast` for safe bit reinterpretation.

## Strings ↔ numbers
`std::stoi`, `std::stod`, `std::to_string`, `std::from_chars`/`std::to_chars` (fast, no exceptions).

## Examples

### Example 1: Implicit conversions and the signed/unsigned trap  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <vector>

int main() {
    int i = 7;
    double d = i / 2;            // integer division first, then converted: 3
    double e = i / 2.0;          // 3.5
    char c = 'A';
    auto sum = c + 1;            // char promoted to int: 66
    std::cout << d << ' ' << e << ' ' << sum << ' ' << static_cast<char>(sum) << '\n';

    std::vector<int> v{10, 20, 30};
    int target = -1;
    std::cout << std::boolalpha;
    std::cout << "-1 < v.size() as unsigned: " << (static_cast<std::size_t>(target) < v.size()) << "  (-1 became " << static_cast<std::size_t>(target) << ")\n";
    std::cout << "-1 < ssize(v) (signed):    " << (target < std::ssize(v)) << "  (C++20 std::ssize avoids the trap)\n";
}
```

### Example 2: static_cast, const_cast, reinterpret_cast and bit_cast  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <bit>
#include <cstdint>
#include <iostream>

void printLabel(char* text) { std::cout << "label: " << text << '\n'; }    // old API without const

int main() {
    double marks = 87.6;
    int rounded = static_cast<int>(marks + 0.5);
    std::cout << "static_cast rounding: " << rounded << '\n';

    enum class Phase { R = 1, Y, B };
    Phase p = static_cast<Phase>(2);
    std::cout << "int 2 as Phase -> " << static_cast<int>(p) << " (Y)\n";

    const char msg[] = "feeder-12";
    printLabel(const_cast<char*>(msg));          // ok only because printLabel does not modify it

    float f = 1.0f;
    auto bits = std::bit_cast<std::uint32_t>(f);  // see the IEEE-754 bits safely
    std::cout << std::hex << "bits of 1.0f: 0x" << bits << std::dec << '\n';

    std::uint32_t value = 0x01020304;
    auto* bytes = reinterpret_cast<unsigned char*>(&value);    // inspect memory byte by byte
    std::cout << "first byte in memory: " << static_cast<int>(bytes[0]) << (bytes[0] == 4 ? " -> little-endian machine\n" : " -> big-endian machine\n");
}
```

### Example 3: Converting between strings and numbers  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <charconv>
#include <iostream>
#include <stdexcept>
#include <string>

int main() {
    std::string s = "2026";
    int year = std::stoi(s);
    double volts = std::stod("231.75");
    std::string back = std::to_string(year + 1) + " / " + std::to_string(volts);
    std::cout << year << ' ' << volts << " -> \"" << back << "\"\n";

    try {
        std::stoi("abc");
    } catch (const std::invalid_argument&) {
        std::cout << "stoi(\"abc\") throws std::invalid_argument\n";
    }
    std::size_t used = 0;
    int partial = std::stoi("42kV", &used);
    std::cout << "stoi(\"42kV\") = " << partial << ", used " << used << " characters\n";

    const char text[] = "1450rpm";
    int rpm = 0;
    auto [ptr, ec] = std::from_chars(text, text + sizeof text - 1, rpm);   // fast, no exceptions
    std::cout << "from_chars -> " << rpm << ", ok " << (ec == std::errc{}) << ", rest \"" << ptr << "\"\n";
}
```

## Practice

1. Convert a temperature typed as text ("36.6") to a double and back to text with one decimal.
2. Show three cases where an implicit conversion changes a value.
3. Why should you prefer `static_cast` over C-style casts?
4. Fix a loop `for (int i = 0; i < v.size(); i++)` so it compiles without a sign-compare warning.

---

[⬅ Day 008](../Day-008-Constants-const-constexpr-consteval-and-enum-Constants/README.md) · [🏠 Home](../README.md) · [Day 010 ➡](../Day-010-Arithmetic-Operators-Integer-Division-and-Overflow/README.md)
