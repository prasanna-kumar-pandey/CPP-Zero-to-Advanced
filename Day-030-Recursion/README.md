# Day 030 · Recursion

_Functions_

Every recursive function needs a **base case** and a **recursive case** that moves toward it.
- Each call has its own stack frame; too deep → **stack overflow** (crash, typically after ~10⁴–10⁵ frames).
- **Memoization** caches results (Fibonacci from O(2ⁿ) to O(n)).
- **Tail recursion** may be optimised by the compiler at `-O2`, but the standard doesn't guarantee it.
- Recursion suits trees, divide and conquer, backtracking; loops use less memory.

## Examples

### Example 1: Classic recursive functions  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <string>

long long factorial(int n) { return n <= 1 ? 1 : n * factorial(n - 1); }
int sumDigits(int n) { return n == 0 ? 0 : n % 10 + sumDigits(n / 10); }
int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }
double power(double x, int n) {
    if (n == 0) return 1;
    if (n < 0) return 1 / power(x, -n);
    double h = power(x, n / 2);
    return n % 2 == 0 ? h * h : h * h * x;
}
std::string reverse(const std::string& s) { return s.empty() ? "" : reverse(s.substr(1)) + s[0]; }
bool isPalindrome(const std::string& s, std::size_t i, std::size_t j) { return i >= j || (s[i] == s[j] && isPalindrome(s, i + 1, j - 1)); }
std::string toBinary(unsigned n) { return n < 2 ? std::to_string(n) : toBinary(n / 2) + std::to_string(n % 2); }

int main() {
    std::cout << "20! = " << factorial(20) << '\n';
    std::cout << "sumDigits(98765) = " << sumDigits(98765) << ", gcd(1071, 462) = " << gcd(1071, 462) << '\n';
    std::cout << "2^-3 = " << power(2, -3) << ", 3^13 = " << power(3, 13) << '\n';
    std::cout << "reverse(\"recursion\") = " << reverse("recursion") << '\n';
    std::string w = "malayalam";
    std::cout << w << " palindrome? " << isPalindrome(w, 0, w.size() - 1) << ", toBinary(37) = " << toBinary(37) << '\n';
}
```

### Example 2: Memoization: exponential to linear  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <cstdint>
#include <iostream>
#include <unordered_map>

long long calls = 0;

std::uint64_t fibSlow(int n) { ++calls; return n < 2 ? static_cast<std::uint64_t>(n) : fibSlow(n - 1) + fibSlow(n - 2); }

std::uint64_t fibMemo(int n, std::unordered_map<int, std::uint64_t>& memo) {
    ++calls;
    if (n < 2) return static_cast<std::uint64_t>(n);
    if (auto it = memo.find(n); it != memo.end()) return it->second;
    return memo[n] = fibMemo(n - 1, memo) + fibMemo(n - 2, memo);
}

int main() {
    calls = 0;
    std::cout << "fibSlow(32) = " << fibSlow(32) << " in " << calls << " calls\n";
    std::unordered_map<int, std::uint64_t> memo;
    calls = 0;
    std::cout << "fibMemo(32) = " << fibMemo(32, memo) << " in " << calls << " calls\n";
    calls = 0;
    std::cout << "fibMemo(90) = " << fibMemo(90, memo) << " in " << calls << " more calls\n";
}
```

### Example 3: Tower of Hanoi, permutations and N-Queens  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

int moves = 0;
void hanoi(int n, char from, char to, char via) {
    if (n == 0) return;
    hanoi(n - 1, from, via, to);
    if (++moves <= 7) std::cout << "  move " << moves << ": disk " << n << ' ' << from << " -> " << to << '\n';
    hanoi(n - 1, via, to, from);
}

void permute(std::string& s, std::size_t k, std::vector<std::string>& out) {
    if (k == s.size()) { out.push_back(s); return; }
    for (std::size_t i = k; i < s.size(); ++i) { std::swap(s[k], s[i]); permute(s, k + 1, out); std::swap(s[k], s[i]); }   // backtrack
}

int solutions = 0;
void queens(std::vector<int>& col, int row) {
    int n = static_cast<int>(col.size());
    if (row == n) { ++solutions; return; }
    for (int c = 0; c < n; ++c) {
        bool safe = true;
        for (int r = 0; r < row && safe; ++r) safe = col[static_cast<std::size_t>(r)] != c && std::abs(col[static_cast<std::size_t>(r)] - c) != row - r;
        if (safe) { col[static_cast<std::size_t>(row)] = c; queens(col, row + 1); }
    }
}

int main() {
    hanoi(4, 'A', 'C', 'B');
    std::cout << "4 disks need " << moves << " moves (2^4 - 1)\n";
    std::string phases = "RYB";
    std::vector<std::string> perms;
    permute(phases, 0, perms);
    std::cout << "permutations of RYB:";
    for (const auto& p : perms) std::cout << ' ' << p;
    std::vector<int> col(8);
    queens(col, 0);
    std::cout << "\n8 queens has " << solutions << " solutions\n";
}
```

## Practice

1. Count how many times a character occurs in a string recursively.
2. Write a recursive binary search.
3. Print all subsets of {1, 2, 3, 4}.
4. Generate all balanced bracket strings of n pairs.

---

[⬅ Day 029](../Day-029-inline-constexpr-Functions-Static-Locals-and-Storage-Duration/README.md) · [🏠 Home](../README.md) · [Day 031 ➡](../Day-031-Lambdas-Anonymous-Functions/README.md)
