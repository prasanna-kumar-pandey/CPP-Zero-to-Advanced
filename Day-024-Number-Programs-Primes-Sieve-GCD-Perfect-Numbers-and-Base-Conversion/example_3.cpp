// Day 024 · Number Programs: Primes, Sieve, GCD, Perfect Numbers and Base Conversion
// Base conversions and Fibonacci limits
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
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
