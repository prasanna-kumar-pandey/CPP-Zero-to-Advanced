# Day 024 · Number Programs: Primes, Sieve, GCD, Perfect Numbers and Base Conversion

_Control Flow_

| Problem | Idea |
|---------|------|
| prime test | divisors up to √n |
| Sieve of Eratosthenes | all primes ≤ N, O(N log log N) |
| prime factors | divide by d while divisible |
| GCD/LCM | `std::gcd`, `std::lcm` or Euclid |
| perfect numbers | sum of proper divisors equals n |
| base conversion | repeated division; `std::to_chars(..., base)`, `std::stoi(s, nullptr, base)` |
| Fibonacci | `unsigned long long` overflows after fib(93) |

## Examples

### Example 1: Sieve of Eratosthenes, twin primes and prime factorisation  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <vector>

int main() {
    const int N = 100;
    std::vector<bool> composite(N + 1, false);
    for (int p = 2; p * p <= N; ++p)
        if (!composite[p])
            for (int m = p * p; m <= N; m += p) composite[m] = true;
    std::cout << "primes:";
    for (int i = 2; i <= N; ++i) if (!composite[i]) std::cout << ' ' << i;
    std::cout << "\ntwin primes:";
    for (int i = 2; i + 2 <= N; ++i) if (!composite[i] && !composite[i + 2]) std::cout << " (" << i << ',' << i + 2 << ')';
    std::cout << '\n';

    long long n = 9'699'690;
    std::cout << n << " =";
    for (long long d = 2; d * d <= n; ++d)
        while (n % d == 0) { std::cout << ' ' << d; n /= d; }
    if (n > 1) std::cout << ' ' << n;
    std::cout << '\n';
}
```

### Example 2: GCD, LCM, perfect numbers and strong numbers  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <numeric>

int gcdEuclid(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }

int main() {
    std::cout << "gcd(84,120) = " << gcdEuclid(84, 120) << " (std::gcd " << std::gcd(84, 120) << "), lcm = " << std::lcm(84, 120) << '\n';
    std::cout << "perfect numbers below 10000:";
    for (int n = 2; n < 10000; ++n) {
        int sum = 1;
        for (int d = 2; d * d <= n; ++d)
            if (n % d == 0) sum += d + (d != n / d ? n / d : 0);
        if (sum == n) std::cout << ' ' << n;
    }
    int fact[10] = {1};
    for (int i = 1; i < 10; ++i) fact[i] = fact[i - 1] * i;
    std::cout << "\nstrong numbers below 100000:";
    for (int n = 1; n < 100000; ++n) {
        int s = 0;
        for (int t = n; t > 0; t /= 10) s += fact[t % 10];
        if (s == n) std::cout << ' ' << n;
    }
    std::cout << '\n';
}
```

### Example 3: Base conversions and Fibonacci limits  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <charconv>
#include <iostream>
#include <limits>
#include <string>

std::string toBase(unsigned long long n, int base) {
    const char* digits = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    if (n == 0) return "0";
    std::string s;
    while (n > 0) { s.insert(s.begin(), digits[n % static_cast<unsigned>(base)]); n /= static_cast<unsigned>(base); }
    return s;
}

int main() {
    unsigned n = 2026;
    std::cout << n << " in base 2 = " << toBase(n, 2) << ", base 7 = " << toBase(n, 7) << ", base 16 = " << toBase(n, 16) << '\n';
    char buf[40];
    auto res = std::to_chars(buf, buf + sizeof buf, 2026, 36);
    std::cout << "to_chars base 36: " << std::string(buf, res.ptr) << ", back: " << std::stoi("1KA", nullptr, 36) << ", stoi hex \"7EA\": " << std::stoi("7EA", nullptr, 16) << '\n';

    unsigned long long a = 0, b = 1;
    int k = 0;
    while (b <= std::numeric_limits<unsigned long long>::max() - a) { auto t = a + b; a = b; b = t; ++k; }
    std::cout << "largest Fibonacci number in 64 bits: fib(" << k + 1 << ") = " << b << '\n';
}
```

## Practice

1. Print all palindromic primes below 1000.
2. Sum of all primes below 2 million with the sieve.
3. Convert a binary string to decimal without library functions.
4. Find all numbers below 1000 whose digit sum is prime.

---

[⬅ Day 023](../Day-023-Pattern-Programs/README.md) · [🏠 Home](../README.md) · [Day 025 ➡](../Day-025-Practice-Day-Loop-Based-Games-and-Simulations/README.md)
