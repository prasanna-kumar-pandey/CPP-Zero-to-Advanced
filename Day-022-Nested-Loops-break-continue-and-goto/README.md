# Day 022 · Nested Loops, break, continue and goto

_Control Flow_

## Nested loops
The inner loop runs completely for each outer iteration (n × m steps): tables, matrices, pairs, patterns.

## Jumping
- `break` — leaves the innermost loop or switch.
- `continue` — skips to the next iteration.
- `return` — leaves the function (cleanest way out of deeply nested loops: put them in a function).
- `goto label;` — C++ has it; acceptable only for breaking out of nested loops in very low-level code. C++ has **no labelled break**, so prefer a function or a flag.

## Examples

### Example 1: Multiplication grid and pairs with a given sum  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <format>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::cout << "   |";
    for (int j = 1; j <= 9; ++j) std::cout << std::format("{:4}", j);
    std::cout << "\n---+" << std::string(36, '-') << '\n';
    for (int i = 1; i <= 9; ++i) {
        std::cout << std::format("{:2} |", i);
        for (int j = 1; j <= 9; ++j) std::cout << std::format("{:4}", i * j);
        std::cout << '\n';
    }
    std::vector<int> a{3, 8, 1, 6, 5, 2, 7};
    std::cout << "pairs with sum 9:";
    for (std::size_t i = 0; i < a.size(); ++i)
        for (std::size_t j = i + 1; j < a.size(); ++j)
            if (a[i] + a[j] == 9) std::cout << " (" << a[i] << "," << a[j] << ")";
    std::cout << '\n';
}
```

### Example 2: break, continue and leaving nested loops cleanly  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <optional>
#include <utility>
#include <vector>

std::optional<std::pair<int, int>> findOverVoltage(const std::vector<std::vector<int>>& grid, int limit) {
    for (int r = 0; r < static_cast<int>(grid.size()); ++r)
        for (int c = 0; c < static_cast<int>(grid[static_cast<std::size_t>(r)].size()); ++c)
            if (grid[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] > limit) return std::pair{r, c};   // return leaves both loops
    return std::nullopt;
}

int main() {
    std::vector<std::vector<int>> readings{{230, 231, 229}, {228, -1, 230}, {233, 262, 229}, {230, 230, 231}};
    for (std::size_t row = 0; row < readings.size(); ++row) {
        bool fault = false;
        for (int v : readings[row]) {
            if (v < 0) { fault = true; break; }            // stop scanning this row
        }
        if (fault) { std::cout << "row " << row << ": faulty sensor, skipped\n"; continue; }
        std::cout << "row " << row << ": readings OK\n";
    }
    if (auto pos = findOverVoltage(readings, 253))
        std::cout << "first over-voltage at row " << pos->first << ", column " << pos->second << '\n';
}
```

### Example 3: goto for escaping nested loops (and why a function is nicer)  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>

int main() {
    const int target = 391;                    // find two primes p, q with p * q = target
    for (int p = 2; p < target; ++p) {
        for (int q = p; q < target; ++q) {
            if (p * q == target) {
                std::cout << target << " = " << p << " x " << q << '\n';
                goto done;                     // jumps out of both loops
            }
            if (p * q > target) break;
        }
    }
    std::cout << "no factors found\n";
done:
    std::cout << "search finished (a function with return is usually clearer than goto)\n";
}
```

## Practice

1. Print all Pythagorean triples with sides up to 50.
2. Print primes below 100 using `continue` in the inner loop.
3. Find the first 2D-array element divisible by 7 and stop all loops.
4. Rewrite the goto example with a function.

---

[⬅ Day 021](../Day-021-Loops-for-and-Range-Based-for/README.md) · [🏠 Home](../README.md) · [Day 023 ➡](../Day-023-Pattern-Programs/README.md)
