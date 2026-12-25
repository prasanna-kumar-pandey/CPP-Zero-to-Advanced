// Day 011 · Relational, Logical and Conditional Operators
// Comparing floating-point numbers safely
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <algorithm>
#include <cmath>
#include <iostream>

bool nearlyEqual(double a, double b, double relTol = 1e-9, double absTol = 1e-12) {
    return std::abs(a - b) <= std::max(relTol * std::max(std::abs(a), std::abs(b)), absTol);
}

int main() {
    double x = 0.1 + 0.2;
    std::cout << std::boolalpha;
    std::cout << "0.1 + 0.2 == 0.3          : " << (x == 0.3) << '\n';
    std::cout << "nearlyEqual(0.1 + 0.2, 0.3): " << nearlyEqual(x, 0.3) << '\n';
    double big1 = 1e15 + 0.1, big2 = 1e15 + 0.2;
    std::cout << "relative tolerance on 1e15 values: " << nearlyEqual(big1, big2) << '\n';
    std::cout << "sqrt(2)^2 == 2? " << (std::sqrt(2.0) * std::sqrt(2.0) == 2.0) << ", nearly? " << nearlyEqual(std::sqrt(2.0) * std::sqrt(2.0), 2.0) << '\n';
}
