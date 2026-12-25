# Day 015 · Formatted Output: iomanip and std::format

_Basics_

## iomanip manipulators
`std::setw(n)` (width, next item only), `std::left`/`right`, `std::setfill('0')`, `std::fixed`, `std::scientific`, `std::setprecision(n)`, `std::hex`/`dec`/`oct`, `std::showpos`, `std::boolalpha`. Most stay active until changed ("sticky").

## std::format (C++20, `<format>`)
Python-like and type-safe:
```cpp
std::format("{:<10}|{:>8.2f}|{:05d}|{:x}|{:+}", name, value, n, n, n)
```
| Spec | Meaning |
|------|---------|
| `{:<10}` `{:>10}` `{:^10}` | left, right, centre in width 10 |
| `{:.2f}` `{:.3e}` | fixed / scientific with precision |
| `{:08.3f}` | zero padded |
| `{:x}` `{:b}` `{:o}` `{:#x}` | hex, binary, octal, with prefix |
| `{0} {1} {0}` | positional arguments |
| `{:*^20}` | custom fill character |
C++23 adds `std::print` / `std::println` (not yet in every compiler).

## Examples

### Example 1: A formatted table with iomanip  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iomanip>
#include <iostream>
#include <string>

int main() {
    struct Row { std::string item; int qty; double price; };
    Row rows[] = {{"MCB 32A", 4, 185.0}, {"Copper wire 90m", 1, 2350.5}, {"LED panel", 12, 420.25}};
    std::cout << std::left << std::setw(18) << "Item" << std::right << std::setw(5) << "Qty" << std::setw(12) << "Price" << std::setw(12) << "Total" << '\n';
    std::cout << std::setfill('-') << std::setw(47) << "" << std::setfill(' ') << '\n';
    double grand = 0;
    std::cout << std::fixed << std::setprecision(2);
    for (const auto& r : rows) {
        double t = r.qty * r.price;
        grand += t;
        std::cout << std::left << std::setw(18) << r.item << std::right << std::setw(5) << r.qty << std::setw(12) << r.price << std::setw(12) << t << '\n';
    }
    std::cout << std::setw(47) << grand << '\n';
    std::cout << "hex " << std::hex << 255 << ", padded " << std::dec << std::setw(6) << std::setfill('0') << 42 << '\n';
}
```

### Example 2: std::format: the modern way  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <format>
#include <iostream>
#include <numbers>
#include <string>

int main() {
    std::string name = "Transformer-T1";
    double load = 187.456;
    int alarms = 3;
    std::cout << std::format("[{:<16}] [{:>10.2f}] [{:^7}]\n", name, load, alarms);
    std::cout << std::format("pi {:.5f}, sci {:.3e}, zero pad {:08.2f}\n", std::numbers::pi, 0.000123, 3.5);
    std::cout << std::format("255 -> hex {:x}, {:#X}, bin {:b}, oct {:o}\n", 255, 255, 255, 255);
    std::cout << std::format("{0} + {0} = {1}, signed {2:+}\n", 21, 42, 7);
    std::cout << std::format("{:*^30}\n", " REPORT ");
    // std::format("{:d}", "text");   compile error: format strings are checked at compile time
}
```

### Example 3: An electricity bill printed with std::format  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <algorithm>
#include <format>
#include <iostream>
#include <string>

int main() {
    double units = 432;
    double slabs[][3] = {{0, 100, 3.0}, {100, 300, 5.5}, {300, 1e9, 7.8}};
    std::cout << std::format("{:=^44}\n{:^44}\n{:=^44}\n", "", "ELECTRICITY BILL - NOV 2026", "");
    double energy = 0;
    for (auto& s : slabs) {
        if (units <= s[0]) break;
        double u = std::min(units, s[1]) - s[0];
        energy += u * s[2];
        std::cout << std::format("  {:>4.0f} - {:<6} {:>6.0f} units x {:4.2f} = {:>9.2f}\n", s[0] + 1, s[1] > 1e8 ? "above" : std::to_string(static_cast<int>(s[1])), u, s[2], u * s[2]);
    }
    double fixedCharge = 120, duty = energy * 0.05;
    std::cout << std::format("  {:<30}{:>12.2f}\n  {:<30}{:>12.2f}\n  {:<30}{:>12.2f}\n", "energy charges", energy, "fixed charge", fixedCharge, "electricity duty 5%", duty);
    std::cout << std::format("{:-^44}\n  {:<30}{:>12.2f}\n", "", "TOTAL PAYABLE (Rs)", energy + fixedCharge + duty);
}
```

## Practice

1. Print a multiplication table with each column 5 wide using `std::format`.
2. Print a number as decimal, hex, octal and binary on one line.
3. Print a progress bar `[#####     ] 50%` for any percentage.
4. Print a receipt with left-aligned item names and right-aligned prices.

---

[⬅ Day 014](../Day-014-Input-with-cin-getline-and-Input-Validation/README.md) · [🏠 Home](../README.md) · [Day 016 ➡](../Day-016-Math-Functions-and-Random-Numbers/README.md)
