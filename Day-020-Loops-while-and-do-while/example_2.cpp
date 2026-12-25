// Day 020 · Loops: while and do-while
// Iterating until convergence: Newton's square root and a cooling capacitor
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <cmath>
#include <format>
#include <iostream>

int main() {
    double n = 10, x = n, prev;
    int it = 0;
    do {
        prev = x;
        x = (x + n / x) / 2;
        ++it;
    } while (std::abs(x - prev) > 1e-12);
    std::cout << std::format("sqrt({}) = {:.12f} after {} iterations\n", n, x, it);

    double v = 400, rc = 2.0, dt = 0.5, t = 0;          // capacitor discharging through a resistor
    while (v > 50) {                                      // until it is safe to touch (< 50 V)
        v -= v / rc * dt;
        t += dt;
    }
    std::cout << std::format("capacitor below 50 V after {:.1f} s (exact: {:.2f} s)\n", t, rc * std::log(400.0 / 50));
}
