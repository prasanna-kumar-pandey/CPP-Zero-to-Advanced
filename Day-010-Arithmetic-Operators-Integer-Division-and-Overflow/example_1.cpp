// Day 010 · Arithmetic Operators, Integer Division and Overflow
// All arithmetic operators
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <cmath>
#include <iostream>

int main() {
    int a = 17, b = 5;
    std::cout << a << " + " << b << " = " << a + b << '\n'
              << a << " - " << b << " = " << a - b << '\n'
              << a << " * " << b << " = " << a * b << '\n'
              << a << " / " << b << " = " << a / b << "  (integer division)\n"
              << a << " % " << b << " = " << a % b << "  (remainder)\n"
              << a << " / " << b << ".0 = " << a / static_cast<double>(b) << '\n'
              << "-17 / 5 = " << -17 / 5 << ", -17 % 5 = " << -17 % 5 << '\n'
              << "fmod(17.5, 5) = " << std::fmod(17.5, 5) << '\n';
    int seconds = 7385;
    std::cout << seconds << " s = " << seconds / 3600 << " h " << seconds % 3600 / 60 << " min " << seconds % 60 << " s\n";
}
