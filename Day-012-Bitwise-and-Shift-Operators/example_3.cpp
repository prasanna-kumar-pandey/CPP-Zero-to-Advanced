// Day 012 · Bitwise and Shift Operators
// C++20 <bit> functions and classic bit tricks
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <bit>
#include <cstdint>
#include <iostream>

int main() {
    for (std::uint32_t x : {1u, 6u, 64u, 100u, 1023u}) {
        std::cout << x << ": popcount " << std::popcount(x) << ", power of two " << std::has_single_bit(x)
                  << ", bit width " << std::bit_width(x) << ", next power of two " << std::bit_ceil(x) << '\n';
    }
    std::uint8_t v = 0b1001'0110;
    std::cout << "rotl by 3: " << +std::rotl(v, 3) << ", leading zeros of 16u: " << std::countl_zero(16u) << '\n';
    int a = 12, b = 25;
    a ^= b; b ^= a; a ^= b;                         // xor swap (a curiosity, not faster in practice)
    std::cout << "xor swapped: a=" << a << " b=" << b << ", 13 is odd? " << (13 & 1) << '\n';
}
