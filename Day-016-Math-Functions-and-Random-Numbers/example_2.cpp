// Day 016 · Math Functions and Random Numbers
// Engineering formulas: AC power, resonance and the quadratic equation
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <cmath>
#include <format>
#include <iostream>
#include <numbers>

int main() {
    double v = 230, i = 15, pf = 0.85;
    double s = v * i, p = s * pf, q = s * std::sin(std::acos(pf));
    std::cout << std::format("S = {:.0f} VA, P = {:.0f} W, Q = {:.0f} VAR, angle = {:.2f} deg\n", s, p, q, std::acos(pf) * 180 / std::numbers::pi);

    double L = 10e-3, C = 100e-6;
    double f0 = 1 / (2 * std::numbers::pi * std::sqrt(L * C));
    std::cout << std::format("resonant frequency of L=10 mH, C=100 uF: {:.2f} Hz\n", f0);

    double a = 2, b = -7, c = 3, disc = b * b - 4 * a * c;
    if (disc >= 0) std::cout << std::format("roots of 2x^2 - 7x + 3: {} and {}\n", (-b + std::sqrt(disc)) / (2 * a), (-b - std::sqrt(disc)) / (2 * a));
}
