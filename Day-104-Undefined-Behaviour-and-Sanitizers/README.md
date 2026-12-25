# Day 104 · Undefined Behaviour and Sanitizers

_Advanced C++ and Tooling_

**Undefined behaviour (UB)**: the standard puts no requirements on the program — it may crash, work, or be "optimised" in surprising ways. Common UB:
| UB | Safe alternative |
|----|------------------|
| out-of-bounds access | `.at()`, `std::span`, range-for |
| signed integer overflow | check before, use wider types, `__builtin_add_overflow` |
| use after free / dangling reference | smart pointers, don't return references to locals |
| uninitialised variables | always initialise (`int x{};`) |
| null pointer dereference | references, `optional`, checks |
| data races | mutexes, atomics |
| shifting by ≥ width or negative | check the shift amount |
| modifying a `const` object, strict-aliasing violations | don't cast away const; `bit_cast` |
## Tools
- `-Wall -Wextra -Wpedantic -Wshadow -Wconversion` warnings, `-Werror` in CI.
- `-fsanitize=address` (ASan: out-of-bounds, use-after-free, leaks), `-fsanitize=undefined` (UBSan), `-fsanitize=thread` (TSan), `-fsanitize=memory` (Clang, uninitialised reads).
- `valgrind`, `clang-tidy`, `cppcheck` static analysers.
- `-D_GLIBCXX_DEBUG` checked standard containers.
Every program of this course is compiled with ASan and UBSan.

## Examples

### Example 1: Detecting overflow before it happens  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <cstdint>
#include <iostream>
#include <limits>
#include <optional>

std::optional<int> safeAdd(int a, int b) {
    if ((b > 0 && a > std::numeric_limits<int>::max() - b) || (b < 0 && a < std::numeric_limits<int>::min() - b)) return std::nullopt;
    return a + b;
}

std::optional<int> safeMul(int a, int b) {
    int r;
    if (__builtin_mul_overflow(a, b, &r)) return std::nullopt;    // GCC/Clang built-in
    return r;
}

int main() {
    int big = std::numeric_limits<int>::max();
    for (auto [a, b] : {std::pair{100, 200}, std::pair{big, 1}, std::pair{-big, -5}}) {
        auto r = safeAdd(a, b);
        std::cout << a << " + " << b << " = " << (r ? std::to_string(*r) : std::string("OVERFLOW (would be UB)")) << '\n';
    }
    auto m = safeMul(100'000, 100'000);
    std::cout << "100000 * 100000 in int: " << (m ? std::to_string(*m) : std::string("overflow")) << ", in int64: " << std::int64_t{100'000} * 100'000 << '\n';
    unsigned u = 0;
    --u;                                                         // unsigned arithmetic wraps: well defined
    std::cout << "unsigned 0 - 1 = " << u << " (defined wrap-around)\n";
}
```

### Example 2: A catalogue of UB patterns and their safe versions  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <array>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

// UB: returning a reference to a local
// const std::string& badName() { std::string s = "temp"; return s; }
std::string goodName() { return "temp"; }                    // return by value (moved, cheap)

int main() {
    std::array<int, 3> a{1, 2, 3};
    // a[3] = 4;                                              // UB: out of bounds (ASan reports it)
    try { a.at(3) = 4; } catch (const std::out_of_range&) { std::cout << "at(3) throws instead of corrupting memory\n"; }

    // int x; std::cout << x;                                 // UB: uninitialised read
    int x{};
    std::cout << "value-initialised x = " << x << '\n';

    std::vector<int> v{1, 2, 3};
    int& first = v[0];
    v.push_back(4);                                           // may reallocate: 'first' could now dangle
    (void)first;                                              // using it here would be UB
    int& firstAgain = v[0];                                   // take references after the change
    std::cout << "re-fetched first element " << firstAgain << '\n';

    auto p = std::make_unique<int>(5);
    int* raw = p.get();
    p.reset();                                                // raw now dangles: *raw would be use-after-free
    raw = nullptr;
    std::cout << "after reset raw is " << (raw ? "valid" : "null, so we cannot misuse it") << '\n';

    int shift = 40;
    unsigned long long safe = shift < 64 ? (1ULL << shift) : 0;   // 1 << 40 on a 32-bit int would be UB
    std::cout << "1 << 40 as 64-bit: " << safe << ", name: " << goodName() << '\n';
}
```

### Example 3: How the optimiser exploits UB: a loop that relies on signed overflow  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <climits>
#include <iostream>

// With signed int, the compiler may assume i + 1 > i ALWAYS holds (overflow is UB), so the check below
// can be deleted entirely at -O2. With unsigned, wrap-around is defined and the check is kept.
bool willIncrease(int i) { return i + 1 > i; }
bool willIncreaseUnsigned(unsigned i) { return i + 1 > i; }

int main() {
    std::cout << std::boolalpha;
    std::cout << "willIncrease(5) = " << willIncrease(5) << '\n';
    std::cout << "willIncreaseUnsigned(UINT_MAX) = " << willIncreaseUnsigned(UINT_MAX) << " (wraps to 0)\n";
    // willIncrease(INT_MAX) is UB: GCC -O2 usually prints true, UBSan reports "signed integer overflow".
    std::cout << "Rule: never rely on what UB 'usually' does.\n";
}
```

## Practice

1. Write a buggy program with an out-of-bounds write, build it with `-fsanitize=address` and read the report.
2. Build a program with a data race using `-fsanitize=thread`.
3. Write `safeSubtract` for `int` with overflow detection.
4. Explain why `i + 1 > i` can be optimised to `true` for signed integers.

---

[⬅ Day 103](../Day-103-Low-Level-C-Unions-Bit-Fields-volatile-Placement-new-and-Alignment/README.md) · [🏠 Home](../README.md) · [Day 105 ➡](../Day-105-Build-Systems-Make-and-CMake-for-a-Multi-Folder-Project/README.md)
