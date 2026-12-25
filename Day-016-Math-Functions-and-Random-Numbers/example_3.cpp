// Day 016 · Math Functions and Random Numbers
// Random numbers with <random>
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <format>
#include <iostream>
#include <random>

int main() {
    std::mt19937 gen(2026);                                  // fixed seed: same output every run
    std::uniform_int_distribution<int> dice(1, 6);
    std::uniform_real_distribution<double> unit(0.0, 1.0);
    std::normal_distribution<double> voltage(230.0, 2.5);
    std::bernoulli_distribution faulty(0.05);

    int counts[7] = {};
    for (int k = 0; k < 60'000; ++k) ++counts[dice(gen)];
    for (int face = 1; face <= 6; ++face) std::cout << std::format("face {}: {}\n", face, counts[face]);

    double sum = 0;
    int faults = 0;
    for (int k = 0; k < 10'000; ++k) { sum += voltage(gen); faults += faulty(gen); }
    std::cout << std::format("mean voltage {:.2f} V, faulty meters {} of 10000 (about 5%)\n", sum / 10'000, faults);

    int inside = 0;                                          // Monte Carlo estimate of pi
    for (int k = 0; k < 200'000; ++k) { double x = unit(gen), y = unit(gen); inside += x * x + y * y <= 1; }
    std::cout << std::format("pi is about {:.4f}\n", 4.0 * inside / 200'000);
}
