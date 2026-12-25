# Day 023 · Pattern Programs

_Control Flow_

## Method
1. Number of rows → outer loop.
2. For each row: how many spaces, stars, numbers? Write formulas in the row number.
3. Use `std::string(n, ch)` to make repeated characters easily.

## Today
Pyramids, diamond, hollow shapes, Floyd's and Pascal's triangles, letter patterns, a number spiral and a checkerboard.

## Examples

### Example 1: Star patterns: pyramid, diamond, hollow box and hourglass  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <string>

int main() {
    int n = 5;
    std::cout << "Pyramid:\n";
    for (int i = 1; i <= n; ++i) std::cout << std::string(static_cast<std::size_t>(n - i), ' ') << std::string(static_cast<std::size_t>(2 * i - 1), '*') << '\n';
    std::cout << "Diamond:\n";
    for (int i = 1; i <= n; ++i) { std::cout << std::string(static_cast<std::size_t>(n - i), ' '); for (int k = 0; k < i; ++k) std::cout << "* "; std::cout << '\n'; }
    for (int i = n - 1; i >= 1; --i) { std::cout << std::string(static_cast<std::size_t>(n - i), ' '); for (int k = 0; k < i; ++k) std::cout << "* "; std::cout << '\n'; }
    std::cout << "Hollow box:\n";
    for (int r = 1; r <= 4; ++r) {
        for (int c = 1; c <= 10; ++c) std::cout << (r == 1 || r == 4 || c == 1 || c == 10 ? '#' : ' ');
        std::cout << '\n';
    }
    std::cout << "Hourglass:\n";
    for (int i = n; i >= 1; --i) std::cout << std::string(static_cast<std::size_t>(n - i), ' ') << std::string(static_cast<std::size_t>(2 * i - 1), '*') << '\n';
    for (int i = 2; i <= n; ++i) std::cout << std::string(static_cast<std::size_t>(n - i), ' ') << std::string(static_cast<std::size_t>(2 * i - 1), '*') << '\n';
}
```

### Example 2: Number patterns: Floyd's triangle, Pascal's triangle and a palindromic pyramid  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <format>
#include <iostream>
#include <string>

int main() {
    int k = 1;
    std::cout << "Floyd's triangle:\n";
    for (int i = 1; i <= 5; ++i) {
        for (int j = 1; j <= i; ++j) std::cout << std::format("{:3}", k++);
        std::cout << '\n';
    }
    std::cout << "Pascal's triangle:\n";
    for (int i = 0; i < 6; ++i) {
        std::cout << std::string(static_cast<std::size_t>((6 - i) * 2), ' ');
        long long c = 1;
        for (int j = 0; j <= i; ++j) { std::cout << std::format("{:4}", c); c = c * (i - j) / (j + 1); }
        std::cout << '\n';
    }
    std::cout << "Palindromic pyramid:\n";
    for (int i = 1; i <= 5; ++i) {
        std::cout << std::string(static_cast<std::size_t>(5 - i), ' ');
        for (int j = 1; j <= i; ++j) std::cout << j;
        for (int j = i - 1; j >= 1; --j) std::cout << j;
        std::cout << '\n';
    }
}
```

### Example 3: Letter pyramid, checkerboard and a number spiral  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <format>
#include <iostream>
#include <string>
#include <vector>

int main() {
    for (int i = 0; i < 5; ++i) {
        std::string row(static_cast<std::size_t>(4 - i), ' ');
        for (char c = 'A'; c <= 'A' + i; ++c) row += c;
        for (char c = static_cast<char>('A' + i - 1); c >= 'A'; --c) row += c;
        std::cout << row << '\n';
    }
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 8; ++c) std::cout << ((r + c) % 2 == 0 ? "##" : "  ");
        std::cout << '\n';
    }
    const int n = 5;
    std::vector<std::vector<int>> s(n, std::vector<int>(n));
    int v = 1, top = 0, bottom = n - 1, left = 0, right = n - 1;
    while (v <= n * n) {
        for (int c = left; c <= right; ++c) s[top][c] = v++;
        ++top;
        for (int r = top; r <= bottom; ++r) s[r][right] = v++;
        --right;
        for (int c = right; c >= left; --c) s[bottom][c] = v++;
        --bottom;
        for (int r = bottom; r >= top; --r) s[r][left] = v++;
        ++left;
    }
    for (const auto& row : s) { for (int x : row) std::cout << std::format("{:3}", x); std::cout << '\n'; }
}
```

## Practice

1. Print a hollow diamond.
2. Print a butterfly pattern.
3. Print the letter X with stars for any odd size.
4. Print 1, 2 2, 3 3 3, … up to n.

---

[⬅ Day 022](../Day-022-Nested-Loops-break-continue-and-goto/README.md) · [🏠 Home](../README.md) · [Day 024 ➡](../Day-024-Number-Programs-Primes-Sieve-GCD-Perfect-Numbers-and-Base-Conversion/README.md)
