// Day 030 · Recursion
// Memoization: exponential to linear
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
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
