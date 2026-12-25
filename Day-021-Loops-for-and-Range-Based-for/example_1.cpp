// Day 021 · Loops: for and Range-Based for
// Counting loops, series and accumulating
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <format>
#include <iostream>

int main() {
    for (int i = 1; i <= 10; ++i) std::cout << i << ' ';
    std::cout << '\n';
    for (int i = 50; i >= 0; i -= 10) std::cout << i << ' ';
    std::cout << '\n';
    for (int i = 1; i <= 1024; i *= 2) std::cout << i << ' ';
    std::cout << '\n';

    double pi = 0;
    for (int k = 0; k < 1'000'000; ++k) pi += (k % 2 == 0 ? 4.0 : -4.0) / (2 * k + 1);
    std::cout << std::format("pi from the Leibniz series: {:.6f}\n", pi);

    double e = 1, term = 1;
    for (int k = 1; k <= 15; ++k) { term /= k; e += term; }
    std::cout << std::format("e from 15 terms: {:.12f}\n", e);
}
