// Day 118 · Coding Problems I: Arrays, Strings, Bits and Math
// Bits and math: single number, power of two, sieve, fast power and GCD
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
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
