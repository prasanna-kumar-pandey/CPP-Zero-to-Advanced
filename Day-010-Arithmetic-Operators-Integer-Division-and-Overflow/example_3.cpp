// Day 010 · Arithmetic Operators, Integer Division and Overflow
// Overflow-safe arithmetic in practice
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>

int main() {
    int units = 2'000'000, ratePaise = 1'500;
    long long bill = static_cast<long long>(units) * ratePaise;     // widen first
    std::cout << "bill in paise: " << bill << '\n';

    int lo = 2'000'000'000, hi = 2'100'000'000;
    std::cout << "midpoint: " << std::midpoint(lo, hi) << " (lo + hi would overflow an int)\n";

    int x = std::numeric_limits<int>::max(), result = 0;
    if (__builtin_add_overflow(x, 1, &result)) std::cout << "x + 1 would overflow: detected safely\n";
    std::uint8_t level = 250;
    level += 10;                                               // unsigned wrap: 4
    std::cout << "uint8_t 250 + 10 = " << +level << " (the unary + prints it as a number)\n";
}
