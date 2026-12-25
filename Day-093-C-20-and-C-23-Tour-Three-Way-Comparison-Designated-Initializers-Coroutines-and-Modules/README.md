# Day 093 · C++20 and C++23 Tour: Three-Way Comparison, Designated Initializers, Coroutines and Modules

_Modern C++ Features_

## C++20 highlights
- **Concepts**, **ranges**, `std::format`, `std::span`, calendar — covered already.
- **`<=>` spaceship operator** with `= default` generates all six comparisons.
- **Designated initializers**: `Config c{.baud = 9600, .parity = 'N'};`.
- **Coroutines**: functions that can suspend (`co_yield`, `co_await`, `co_return`) — generators, async I/O. C++23 adds `std::generator` (not yet in every compiler).
- **Modules**: `export module grid;` / `import grid;` replace header includes (faster builds, no macro leaks). Build-system support is still maturing.
- `consteval`, `constinit`, `std::jthread`, `std::latch/barrier/semaphore`, `using enum`, `std::bit_cast`, `std::numbers`, `starts_with/ends_with`, `contains`, lambda templates.

## C++23 highlights
`std::expected`, `std::print` / `std::println`, `std::mdspan`, `std::flat_map`, `if consteval`, deducing `this`, `std::ranges::to`, `std::views::enumerate/zip/chunk`, `[[assume]]`, `std::stacktrace`, `std::unreachable()`, `import std;`.

## Examples

### Example 1: Spaceship operator, designated initializers and using enum  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <compare>
#include <iostream>
#include <set>
#include <string>

struct Version {
    int major, minor, patch;
    auto operator<=>(const Version&) const = default;          // all six comparisons, member by member
};

struct PortConfig {
    std::string name = "COM1";
    int baud = 9600;
    char parity = 'N';
    int stopBits = 1;
};

enum class Phase { R, Y, B };

const char* colour(Phase p) {
    switch (p) {
        using enum Phase;                                       // C++20: no need to write Phase:: in every case
        case R: return "red";
        case Y: return "yellow";
        case B: return "blue";
    }
    return "?";
}

int main() {
    Version a{1, 4, 2}, b{1, 10, 0};
    std::cout << std::boolalpha << (a < b) << ' ' << (a == Version{1, 4, 2}) << ' ' << ((a <=> b) < 0) << '\n';
    std::set<Version> releases{{2, 0, 0}, {1, 4, 2}, {1, 10, 0}};
    for (auto v : releases) std::cout << v.major << '.' << v.minor << '.' << v.patch << ' ';
    PortConfig modbus{.name = "COM4", .baud = 19200, .parity = 'E'};    // the rest keep their defaults
    std::cout << '\n' << modbus.name << ' ' << modbus.baud << ' ' << modbus.parity << ' ' << modbus.stopBits << '\n';
    std::cout << colour(Phase::Y) << '\n';
    auto cmp = 2.5 <=> 1.0;
    std::cout << "2.5 <=> 1.0 is greater: " << (cmp > 0) << '\n';
}
```

### Example 2: A coroutine generator written from scratch  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <coroutine>
#include <exception>
#include <iostream>

template <typename T>
class Generator {
public:
    struct promise_type {
        T current{};
        Generator get_return_object() { return Generator{std::coroutine_handle<promise_type>::from_promise(*this)}; }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(T v) noexcept { current = v; return {}; }
        void return_void() noexcept {}
        void unhandled_exception() { std::terminate(); }
    };
    explicit Generator(std::coroutine_handle<promise_type> h) : h_(h) {}
    Generator(const Generator&) = delete;
    Generator(Generator&& o) noexcept : h_(o.h_) { o.h_ = {}; }
    ~Generator() { if (h_) h_.destroy(); }
    bool next() { h_.resume(); return !h_.done(); }            // run until the next co_yield
    T value() const { return h_.promise().current; }
private:
    std::coroutine_handle<promise_type> h_;
};

Generator<unsigned long long> fibonacci() {
    unsigned long long a = 0, b = 1;
    while (true) {
        co_yield a;                                            // suspend here and hand out a value
        auto t = a + b; a = b; b = t;
    }
}

Generator<double> rampProfile(double from, double to, double step) {
    for (double p = from; p <= to; p += step) co_yield p;      // a soft-start ramp for a motor drive
}

int main() {
    auto fib = fibonacci();
    for (int i = 0; i < 12 && fib.next(); ++i) std::cout << fib.value() << ' ';
    std::cout << '\n';
    auto ramp = rampProfile(0, 50, 12.5);
    while (ramp.next()) std::cout << "set speed " << ramp.value() << "%\n";
}
```

### Example 3: More modern features: bit_cast, bit operations, lambda templates and contains  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <bit>
#include <cstdint>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    float f = 230.5f;
    auto bits = std::bit_cast<std::uint32_t>(f);              // safe type punning (no UB)
    std::cout << std::hex << "bits of 230.5f: 0x" << bits << std::dec << '\n';
    std::uint32_t mask = 0b1011'0000;
    std::cout << "popcount " << std::popcount(mask) << ", countr_zero " << std::countr_zero(mask) << ", has_single_bit(64) " << std::boolalpha << std::has_single_bit(64u)
              << ", bit_ceil(100) " << std::bit_ceil(100u) << ", rotl(0b10000001, 1) = " << static_cast<int>(std::rotl(std::uint8_t{0b1000'0001}, 1)) << '\n';
    std::cout << "this machine is little-endian: " << (std::endian::native == std::endian::little) << '\n';
    auto sumAll = []<typename T>(const std::vector<T>& v) { T s{}; for (const T& x : v) s += x; return s; };   // lambda template
    std::cout << sumAll(std::vector<int>{1, 2, 3}) << ' ' << sumAll(std::vector<double>{0.5, 0.25}) << '\n';
    std::map<std::string, int> m{{"MCB", 4}};
    std::string file = "load_2026.csv";
    std::cout << m.contains("MCB") << ' ' << file.starts_with("load") << ' ' << file.ends_with(".csv") << '\n';
}
```

### Example 4: Modules: a two-file sketch (read-only, needs a module-aware build)  ([`example_4.cpp`](example_4.cpp))

```cpp
// NORUN
// Modules need special build support (g++ -fmodules-ts, MSVC /std:c++latest, or CMake 3.28+),
// so this file is only an illustration of the syntax.
//
// ---- grid.cppm ----
// export module grid;
// import <string>;
// export namespace grid {
//     double power(double v, double i, double pf) { return v * i * pf; }
//     std::string unit() { return "W"; }
// }
// int helper() { return 1; }          // not exported: invisible to importers
//
// ---- main.cpp ----
// import grid;
// import <iostream>;
// int main() { std::cout << grid::power(230, 10, 0.8) << ' ' << grid::unit() << '\n'; }
//
// Build with GCC:   g++ -std=c++20 -fmodules-ts -xc++-system-header iostream string
//                   g++ -std=c++20 -fmodules-ts grid.cppm main.cpp -o app
// C++23 adds 'import std;' to import the whole standard library at once.
int main() {}
```

## Practice

1. Give a `Student` struct a defaulted `<=>` and sort a vector of them.
2. Write a coroutine generator that yields the prime numbers.
3. Use designated initializers for a `Settings` struct with 6 fields.
4. List five C++23 features and check which ones your compiler supports.

---

[⬅ Day 092](../Day-092-Attributes-std-format-span-and-string-view-Revisited/README.md) · [🏠 Home](../README.md) · [Day 094 ➡](../Day-094-Modern-C-Practice-Day-A-Meter-Data-Pipeline/README.md)
