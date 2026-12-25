// Day 042 · References vs Pointers, and Function Pointers
// Function pointers and a dispatch table
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <array>
#include <iostream>
#include <string>

double add(double a, double b) { return a + b; }
double sub(double a, double b) { return a - b; }
double mul(double a, double b) { return a * b; }
double divide(double a, double b) { return b == 0 ? 0 : a / b; }

using BinaryOp = double (*)(double, double);

struct Command { char symbol; BinaryOp fn; };

double apply(BinaryOp op, double a, double b) { return op(a, b); }

int main() {
    std::array<Command, 4> table{{{'+', add}, {'-', sub}, {'*', mul}, {'/', divide}}};
    for (const auto& c : table) std::cout << "12 " << c.symbol << " 4 = " << apply(c.fn, 12, 4) << '\n';
    BinaryOp chosen = &mul;
    std::cout << "via a stored pointer: " << chosen(6, 7) << '\n';
}
