# Day 118 · Coding Problems I: Arrays, Strings, Bits and Math

_Interview Preparation_

Patterns that solve most array/string questions:
- Prefix sums, Kadane's algorithm (maximum subarray), Boyer–Moore majority vote
- Hashing for "seen before" questions
- Sorting first, then two pointers
- In-place tricks: reverse to rotate, Dutch national flag partition
- Bit tricks: `x & (x - 1)` clears the lowest set bit, XOR to find the unique number, `x & -x` lowest bit
- Math: GCD (Euclid), sieve of Eratosthenes, fast power (binary exponentiation), modular arithmetic
State complexity and edge cases (empty input, one element, all negative, overflow) in the interview.

## Examples

### Example 1: Kadane, rotate by reversal, Dutch flag and majority element  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <vector>

void print(const char* l, const std::vector<int>& v) { std::cout << l << ':'; for (int x : v) std::cout << ' ' << x; std::cout << '\n'; }

int main() {
    std::vector<int> profit{-2, 1, -3, 4, -1, 2, 1, -5, 4};
    int best = profit[0], cur = 0;
    std::size_t s = 0, bs = 0, be = 0;
    for (std::size_t i = 0; i < profit.size(); ++i) {
        if (cur <= 0) { cur = profit[i]; s = i; } else cur += profit[i];
        if (cur > best) { best = cur; bs = s; be = i; }
    }
    std::cout << "maximum subarray sum " << best << " from index " << bs << " to " << be << '\n';
    std::vector<int> v{1, 2, 3, 4, 5, 6, 7};
    std::size_t k = 3;
    std::reverse(v.begin(), v.end());
    std::reverse(v.begin(), v.begin() + static_cast<long>(k));
    std::reverse(v.begin() + static_cast<long>(k), v.end());
    print("rotated right by 3", v);
    std::vector<int> flags{2, 0, 1, 2, 1, 0, 0, 2, 1};
    std::size_t lo = 0, mid = 0, hi = flags.size();
    while (mid < hi) {
        if (flags[mid] == 0) std::swap(flags[lo++], flags[mid++]);
        else if (flags[mid] == 1) ++mid;
        else std::swap(flags[mid], flags[--hi]);
    }
    print("dutch flag", flags);
    std::vector<int> votes{3, 1, 3, 3, 2, 3, 3, 1};
    int cand = 0, count = 0;
    for (int x : votes) { if (count == 0) cand = x; count += x == cand ? 1 : -1; }
    std::cout << "majority element " << cand << '\n';
}
```

### Example 2: Strings: palindromes, anagrams, reverse words and string compression  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <algorithm>
#include <array>
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

bool isPalindrome(const std::string& s) {                     // ignore case and non-letters
    std::size_t i = 0, j = s.size();
    while (i < j) {
        if (!std::isalnum(static_cast<unsigned char>(s[i]))) { ++i; continue; }
        if (!std::isalnum(static_cast<unsigned char>(s[j - 1]))) { --j; continue; }
        if (std::tolower(static_cast<unsigned char>(s[i])) != std::tolower(static_cast<unsigned char>(s[j - 1]))) return false;
        ++i; --j;
    }
    return true;
}

bool anagrams(const std::string& a, const std::string& b) {
    std::array<int, 26> c{};
    for (char x : a) if (std::isalpha(static_cast<unsigned char>(x))) ++c[static_cast<std::size_t>(std::tolower(static_cast<unsigned char>(x)) - 'a')];
    for (char x : b) if (std::isalpha(static_cast<unsigned char>(x))) --c[static_cast<std::size_t>(std::tolower(static_cast<unsigned char>(x)) - 'a')];
    return std::all_of(c.begin(), c.end(), [](int n) { return n == 0; });
}

std::string reverseWords(const std::string& s) {
    std::istringstream in(s);
    std::vector<std::string> w;
    for (std::string x; in >> x;) w.push_back(x);
    std::string out;
    for (auto it = w.rbegin(); it != w.rend(); ++it) out += (out.empty() ? "" : " ") + *it;
    return out;
}

std::string compress(const std::string& s) {                  // aaabcc -> a3b1c2, only if shorter
    std::string out;
    for (std::size_t i = 0; i < s.size();) {
        std::size_t j = i;
        while (j < s.size() && s[j] == s[i]) ++j;
        out += s[i];
        out += std::to_string(j - i);
        i = j;
    }
    return out.size() < s.size() ? out : s;
}

int main() {
    std::cout << std::boolalpha << isPalindrome("A man, a plan, a canal: Panama") << ' ' << isPalindrome("Kurukshetra") << '\n';
    std::cout << anagrams("Listen", "Silent") << ' ' << anagrams("Dormitory", "dirty room") << ' ' << anagrams("volt", "watt") << '\n';
    std::cout << reverseWords("  power flows   from source to load ") << '\n';
    std::cout << compress("aaaabbbccddddd") << ' ' << compress("abc") << '\n';
}
```

### Example 3: Bits and math: single number, power of two, sieve, fast power and GCD  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <numeric>
#include <vector>

long long powMod(long long base, long long exp, long long mod) {
    long long r = 1;
    base %= mod;
    while (exp) {
        if (exp & 1) r = r * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return r;
}

int main() {
    std::vector<int> v{4, 1, 2, 1, 2, 7, 4};
    int unique = 0;
    for (int x : v) unique ^= x;                                       // pairs cancel out
    std::cout << "number appearing once: " << unique << '\n';
    for (unsigned x : {64u, 96u, 1u, 0u}) std::cout << x << " power of two? " << std::boolalpha << (x && !(x & (x - 1))) << '\n';
    unsigned bits = 0b1011'0110;
    int ones = 0;
    for (unsigned t = bits; t; t &= t - 1) ++ones;                    // Kernighan: one step per set bit
    std::cout << "set bits in 0b10110110: " << ones << ", lowest set bit value: " << (bits & (~bits + 1)) << '\n';
    const int n = 60;
    std::vector<bool> composite(n + 1);
    std::cout << "primes up to 60:";
    for (int i = 2; i <= n; ++i) {
        if (composite[static_cast<std::size_t>(i)]) continue;
        std::cout << ' ' << i;
        for (int j = i * i; j <= n; j += i) composite[static_cast<std::size_t>(j)] = true;
    }
    std::cout << "\n2^100 mod 1e9+7 = " << powMod(2, 100, 1'000'000'007) << '\n';
    std::cout << "gcd(84, 126) = " << std::gcd(84, 126) << ", lcm(12, 18) = " << std::lcm(12, 18) << '\n';
}
```

## Practice

1. Find the missing number in 1..n using XOR or a sum formula.
2. Product of array except self without division.
3. Longest palindromic substring (expand around centre).
4. Check if one string is a rotation of another.

---

[⬅ Day 117](../Day-117-Output-Prediction-Puzzles/README.md) · [🏠 Home](../README.md) · [Day 119 ➡](../Day-119-Coding-Problems-II-Design-Questions-in-C/README.md)
