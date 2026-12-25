// Day 012 · Bitwise and Shift Operators
// Bit operations and std::bitset
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <bitset>
#include <iostream>

int main() {
    unsigned a = 0b1100'1010, b = 0b1010'0110;
    std::cout << "a     = " << std::bitset<8>(a) << '\n'
              << "b     = " << std::bitset<8>(b) << '\n'
              << "a & b = " << std::bitset<8>(a & b) << '\n'
              << "a | b = " << std::bitset<8>(a | b) << '\n'
              << "a ^ b = " << std::bitset<8>(a ^ b) << '\n'
              << "~a    = " << std::bitset<8>(~a) << '\n'
              << "a << 2= " << std::bitset<10>(a << 2) << '\n'
              << "a >> 3= " << std::bitset<8>(a >> 3) << '\n';
    std::bitset<16> flags("0000000000101001");
    std::cout << "flags set: " << flags.count() << ", bit 3 is " << flags.test(3) << ", as number " << flags.to_ulong() << '\n';
}
