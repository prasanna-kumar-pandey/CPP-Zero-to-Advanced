# Day 092 · Attributes, std::format, span and string_view Revisited

_Modern C++ Features_

## Attributes
| Attribute | Purpose |
|-----------|---------|
| `[[nodiscard]]` | warn if a return value is ignored (`[[nodiscard("reason")]]` C++20) |
| `[[maybe_unused]]` | silence unused warnings |
| `[[deprecated("msg")]]` | warn on use |
| `[[fallthrough]]` | intentional switch fall-through |
| `[[likely]]` / `[[unlikely]]` | branch hints (C++20) |
| `[[noreturn]]` | function never returns |
| `[[no_unique_address]]` | empty member takes no space (C++20) |
| `[[assume(expr)]]` | optimiser hint (C++23) |

## std::format (C++20, `<format>`)
Python-like: `std::format("{:>8.2f} {:#x} {:08b} {}", x, n, n, s)`; width/alignment `{:<10}`, `{:^10}`, fill `{:*^10}`, sign `{:+}`, positional `{0} {1} {0}`. Custom types: specialise `std::formatter`. (`std::print` is C++23.)

## span and string_view
Non-owning views — cheap to pass by value; must not outlive the data.

## Examples

### Example 1: Attributes in practice  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <cstdlib>
#include <iostream>
#include <string>

[[nodiscard]] bool connect(const std::string& host) { return !host.empty(); }

[[deprecated("use readKwh() instead")]] int readUnits() { return 42; }
int readKwh() { return 42; }

[[noreturn]] void fatal(const std::string& msg) { std::cerr << "fatal: " << msg << '\n'; std::exit(3); }

struct Empty {};
struct WithPolicy { int value; [[no_unique_address]] Empty policy; };
struct WithoutAttr { int value; Empty policy; };

int classify(int code) {
    if (code == 0) [[likely]] return 0;
    else [[unlikely]] return 1;
}

int main() {
    if (!connect("scada.local")) fatal("no connection");
    // connect("x");        warning: ignoring return value marked nodiscard
    // readUnits();         warning: 'readUnits' is deprecated: use readKwh() instead
    [[maybe_unused]] int debugOnly = readKwh();
    std::cout << "sizeof with [[no_unique_address]]: " << sizeof(WithPolicy) << ", without: " << sizeof(WithoutAttr) << '\n';
    std::cout << "classify: " << classify(0) << classify(5) << '\n';
}
```

### Example 2: std::format: widths, precision, alignment, bases and custom types  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <format>
#include <iostream>
#include <string>
#include <vector>

struct Phasor { double mag, deg; };

template <>
struct std::formatter<Phasor> : std::formatter<std::string> {
    auto format(const Phasor& p, std::format_context& ctx) const {
        return std::formatter<std::string>::format(std::format("{:.1f}∠{:.1f}°", p.mag, p.deg), ctx);
    }
};

int main() {
    std::cout << std::format("{:<10}|{:^10}|{:>10}|\n", "left", "centre", "right");
    std::cout << std::format("{:*^24}\n", " BILL ");
    std::cout << std::format("{:8.2f} {:+.1f} {:e}\n", 2823.625, 3.0, 0.000123);
    std::cout << std::format("dec {0} hex {0:#x} oct {0:o} bin {0:08b}\n", 202);
    std::cout << std::format("{1} before {0}\n", "second", "first");
    std::vector<std::pair<std::string, double>> items{{"Units 245 @ 6.5", 1592.5}, {"Fixed charge", 100}, {"Duty 5%", 84.63}};
    for (const auto& [name, amt] : items) std::cout << std::format("{:<20}{:>10.2f}\n", name, amt);
    std::cout << std::format("voltage {}  current {}\n", Phasor{230, 0}, Phasor{12.4, -36.9});
}
```

### Example 3: span and string_view: one function for many kinds of data  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <array>
#include <iostream>
#include <numeric>
#include <span>
#include <string>
#include <string_view>
#include <vector>

double average(std::span<const double> s) { return s.empty() ? 0 : std::accumulate(s.begin(), s.end(), 0.0) / static_cast<double>(s.size()); }

void scale(std::span<double> s, double k) { for (double& x : s) x *= k; }        // writable span

std::string_view fieldN(std::string_view line, std::size_t n) {                     // no copies at all
    for (std::size_t i = 0; i < n; ++i) line.remove_prefix(line.find(',') + 1);
    return line.substr(0, line.find(','));
}

int main() {
    double raw[] = {1.0, 2.0, 3.0, 4.0};
    std::array<double, 3> arr{230, 231, 229};
    std::vector<double> vec{49.9, 50.0, 50.1, 50.2};
    std::cout << average(raw) << ' ' << average(arr) << ' ' << average(vec) << ' ' << average(std::span(vec).subspan(1, 2)) << '\n';
    scale(raw, 10);
    std::cout << "scaled C array: " << raw[0] << ' ' << raw[3] << '\n';
    std::string line = "EM-104,Sector 7,231.4,12.8,OK";
    std::cout << "field 1 = [" << fieldN(line, 1) << "], field 3 = [" << fieldN(line, 3) << "]\n";
}
```

## Practice

1. Mark a function that returns an error code `[[nodiscard]]` and see the warning.
2. Print a multiplication table with `std::format` and aligned columns.
3. Write a `std::formatter` for a `Date` struct.
4. Write `maxOf(std::span<const int>)` and call it with an array, a vector and a part of a vector.

---

[⬅ Day 091](../Day-091-constexpr-consteval-constinit-and-Compile-Time-Programming/README.md) · [🏠 Home](../README.md) · [Day 093 ➡](../Day-093-C-20-and-C-23-Tour-Three-Way-Comparison-Designated-Initializers-Coroutines-and-Modules/README.md)
