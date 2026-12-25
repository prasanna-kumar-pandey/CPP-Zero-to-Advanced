# Day 007 · Fundamental Data Types and Their Limits

_Basics_

## Types and typical sizes (64-bit systems)
| Type | Size | Range / precision |
|------|------|-------------------|
| `bool` | 1 | true/false |
| `char` | 1 | −128…127 or 0…255 |
| `short` | 2 | −32,768…32,767 |
| `int` | 4 | about ±2.1 × 10⁹ |
| `long` | 4 (Windows) / 8 (Linux) | |
| `long long` | 8 | about ±9.2 × 10¹⁸ |
| `float` | 4 | ~7 significant digits |
| `double` | 8 | ~15–16 significant digits |
| `long double` | 8–16 | more precision |
`unsigned` versions have no negatives and double the positive range.

## Fixed-width integers (`<cstdint>`)
`int8_t`, `uint8_t`, `int16_t`, `int32_t`, `int64_t`, `uint64_t` — exact sizes, essential for file formats, networking and embedded code. `std::size_t` is the unsigned type for sizes and indexes.

## Limits
`std::numeric_limits<T>::max()`, `min()`, `lowest()`, `epsilon()`, `digits10`, `infinity()`. Signed overflow is **undefined behaviour**; unsigned overflow wraps around.

## Examples

### Example 1: Sizes and limits of the fundamental types  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <cstdint>
#include <iostream>
#include <limits>

int main() {
    std::cout << "type          bytes  min                    max\n";
    std::cout << "short         " << sizeof(short) << "      " << std::numeric_limits<short>::min() << "                 " << std::numeric_limits<short>::max() << '\n';
    std::cout << "int           " << sizeof(int) << "      " << std::numeric_limits<int>::min() << "            " << std::numeric_limits<int>::max() << '\n';
    std::cout << "long long     " << sizeof(long long) << "      " << std::numeric_limits<long long>::min() << "   " << std::numeric_limits<long long>::max() << '\n';
    std::cout << "unsigned int  " << sizeof(unsigned) << "      0                      " << std::numeric_limits<unsigned>::max() << '\n';
    std::cout << "float         " << sizeof(float) << "      digits " << std::numeric_limits<float>::digits10 << ", max " << std::numeric_limits<float>::max() << '\n';
    std::cout << "double        " << sizeof(double) << "      digits " << std::numeric_limits<double>::digits10 << ", epsilon " << std::numeric_limits<double>::epsilon() << '\n';
    std::cout << "int8_t " << sizeof(std::int8_t) << ", int64_t " << sizeof(std::int64_t) << ", size_t " << sizeof(std::size_t) << ", bool " << sizeof(bool) << '\n';
}
```

### Example 2: Integer overflow, unsigned wrap-around and floating-point precision  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <limits>

int main() {
    unsigned int u = 0;
    u = u - 1;                                       // unsigned: wraps to the maximum (well defined)
    std::cout << "unsigned 0 - 1 = " << u << '\n';

    std::int32_t big = std::numeric_limits<std::int32_t>::max();
    std::int64_t safe = static_cast<std::int64_t>(big) + 1;   // widen BEFORE adding: no overflow
    std::cout << "int32 max + 1 computed in 64 bits = " << safe << '\n';

    float f = 0.1f;
    double d = 0.1;
    std::cout << std::setprecision(20) << "float 0.1  = " << f << "\ndouble 0.1 = " << d << '\n';
    std::cout << "0.1 + 0.2 == 0.3 ? " << std::boolalpha << (0.1 + 0.2 == 0.3) << '\n';
    double sum = 0;
    for (int i = 0; i < 10; ++i) sum += 0.1;
    std::cout << "ten times 0.1 = " << sum << '\n' << std::setprecision(6);
    std::cout << "1/0.0 = " << 1 / 0.0 << ", is infinity: " << (1 / 0.0 == std::numeric_limits<double>::infinity()) << '\n';
}
```

### Example 3: Choosing the right type for engineering data  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <cstdint>
#include <iostream>

int main() {
    std::uint16_t adcReading = 3071;          // a 12-bit ADC value fits in 16 bits
    double vRef = 3.3;
    double volts = adcReading * vRef / 4095;
    std::uint64_t energyWh = 12'345'678'901ULL;  // lifetime meter energy can exceed 32 bits
    bool breakerClosed = true;
    char phase = 'R';
    std::cout << "ADC " << adcReading << " -> " << volts << " V\n";
    std::cout << "lifetime energy " << energyWh / 1000.0 << " kWh\n";
    std::cout << "breaker closed: " << breakerClosed << ", phase " << phase << '\n';
    std::cout << "sizes: uint16_t " << sizeof adcReading << ", uint64_t " << sizeof energyWh << ", bool " << sizeof breakerClosed << '\n';
}
```

## Practice

1. Print the size and range of `char`, `long` and `long double` on your machine.
2. Compute 20! with `int`, `long long` and `double`. Which one is correct?
3. Which type would you use for: population of India, temperature, a pixel colour channel, a file size?
4. Why is `0.1 + 0.2 == 0.3` false?

---

[⬅ Day 006](../Day-006-Variables-Initialization-and-auto/README.md) · [🏠 Home](../README.md) · [Day 008 ➡](../Day-008-Constants-const-constexpr-consteval-and-enum-Constants/README.md)
