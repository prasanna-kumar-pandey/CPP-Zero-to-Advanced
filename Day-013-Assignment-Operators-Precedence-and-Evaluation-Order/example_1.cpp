// Day 013 · Assignment Operators, Precedence and Evaluation Order
// Compound assignment operators
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>

int main() {
    double balance = 10'000;
    balance += 2'500;     std::cout << "deposit   -> " << balance << '\n';
    balance -= 1'200;     std::cout << "withdraw  -> " << balance << '\n';
    balance *= 1.07;      std::cout << "interest  -> " << balance << '\n';
    balance /= 2;         std::cout << "split     -> " << balance << '\n';
    int bits = 0b0001;
    bits <<= 3;           std::cout << "<<= 3     -> " << bits << '\n';
    bits |= 0b0011;       std::cout << "|= 0b0011 -> " << bits << '\n';
    int n = 47;
    n %= 10;              std::cout << "47 %= 10  -> " << n << '\n';
}
