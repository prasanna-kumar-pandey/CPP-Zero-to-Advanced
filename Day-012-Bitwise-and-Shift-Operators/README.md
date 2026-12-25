# Day 012 · Bitwise and Shift Operators

_Basics_

## Bitwise operators
`&` (and), `|` (or), `^` (xor), `~` (not), `<<` (left shift), `>>` (right shift).

## Common tricks
| Task | Code |
|------|------|
| is bit k set? | `(x >> k) & 1` |
| set bit k | `x |= 1u << k` |
| clear bit k | `x &= ~(1u << k)` |
| toggle bit k | `x ^= 1u << k` |
| is power of two? | `x && !(x & (x - 1))` |
| multiply/divide by 2ᵏ | `x << k`, `x >> k` |

Use **unsigned** types for bit work (shifting negative numbers and shifting by ≥ width are undefined/implementation-defined).

## C++20 `<bit>` and `std::bitset`
`std::popcount`, `std::countl_zero`, `std::has_single_bit`, `std::bit_width`, `std::rotl`; `std::bitset<N>` prints and manipulates fixed sets of bits.

## Examples

### Example 1: Bit operations and std::bitset  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <bitset>
#include <iostream>

int main() {
    unsigned a = 0b1100'1010, b = 0b1010'0110;
    std::cout << "a     = " << std::bitset<8>(a) << '\n'
              << "b     = " << std::bitset<8>(b) << '\n'
              << "a & b = " << std::bitset<8>(a & b) << '\n'
              << "a | b = " << std::bitset<8>(a | b) << '\n'
              << "a ^ b = " << std::bitset<8>(a ^ b) << '\n'
              << "~a    = " << std::bitset<8>(~a) << '\n'
              << "a << 2= " << std::bitset<10>(a << 2) << '\n'
              << "a >> 3= " << std::bitset<8>(a >> 3) << '\n';
    std::bitset<16> flags("0000000000101001");
    std::cout << "flags set: " << flags.count() << ", bit 3 is " << flags.test(3) << ", as number " << flags.to_ulong() << '\n';
}
```

### Example 2: A status register: packing breaker and alarm flags into one byte  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <bitset>
#include <cstdint>
#include <iostream>

enum Status : std::uint8_t {
    BreakerClosed = 1u << 0,
    EarthFault = 1u << 1,
    OverCurrent = 1u << 2,
    LowGas = 1u << 3,
    RemoteMode = 1u << 4,
};

void show(std::uint8_t reg) {
    std::cout << std::bitset<8>(reg) << " :";
    if (reg & BreakerClosed) std::cout << " CLOSED"; else std::cout << " OPEN";
    if (reg & EarthFault) std::cout << " EARTH-FAULT";
    if (reg & OverCurrent) std::cout << " OVER-CURRENT";
    if (reg & LowGas) std::cout << " LOW-SF6";
    if (reg & RemoteMode) std::cout << " REMOTE";
    std::cout << '\n';
}

int main() {
    std::uint8_t reg = 0;
    reg |= BreakerClosed | RemoteMode;     show(reg);
    reg |= OverCurrent;                     show(reg);
    reg &= static_cast<std::uint8_t>(~BreakerClosed);   show(reg);   // trip: clear the closed bit
    reg ^= RemoteMode;                      show(reg);   // toggle
    reg &= static_cast<std::uint8_t>(~OverCurrent);     show(reg);   // reset the alarm
}
```

### Example 3: C++20 <bit> functions and classic bit tricks  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <bit>
#include <cstdint>
#include <iostream>

int main() {
    for (std::uint32_t x : {1u, 6u, 64u, 100u, 1023u}) {
        std::cout << x << ": popcount " << std::popcount(x) << ", power of two " << std::has_single_bit(x)
                  << ", bit width " << std::bit_width(x) << ", next power of two " << std::bit_ceil(x) << '\n';
    }
    std::uint8_t v = 0b1001'0110;
    std::cout << "rotl by 3: " << +std::rotl(v, 3) << ", leading zeros of 16u: " << std::countl_zero(16u) << '\n';
    int a = 12, b = 25;
    a ^= b; b ^= a; a ^= b;                         // xor swap (a curiosity, not faster in practice)
    std::cout << "xor swapped: a=" << a << " b=" << b << ", 13 is odd? " << (13 & 1) << '\n';
}
```

## Practice

1. Count the set bits of a number without `std::popcount`.
2. Reverse the bits of an 8-bit value.
3. Store 8 lamp states in one byte and write functions to switch lamps on/off.
4. Check whether a number is a power of 4 using bit operations.

---

[⬅ Day 011](../Day-011-Relational-Logical-and-Conditional-Operators/README.md) · [🏠 Home](../README.md) · [Day 013 ➡](../Day-013-Assignment-Operators-Precedence-and-Evaluation-Order/README.md)
