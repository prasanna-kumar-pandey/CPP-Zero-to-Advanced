// Day 021 · Loops: for and Range-Based for
// Index types done right, and a table of three-phase power values
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <cmath>
#include <format>
#include <iostream>
#include <vector>

int main() {
    std::vector<double> pf{0.7, 0.8, 0.9, 1.0};
    for (std::size_t i = 0; i < pf.size(); ++i) std::cout << "pf[" << i << "] = " << pf[i] << '\n';   // unsigned index
    for (int i = static_cast<int>(pf.size()) - 1; i >= 0; --i) std::cout << pf[static_cast<std::size_t>(i)] << ' ';   // counting down safely
    std::cout << "\n\n";

    std::cout << std::format("{:>6} | {:>8} {:>8} {:>8} {:>8}\n", "I (A)", "pf 0.7", "pf 0.8", "pf 0.9", "pf 1.0");
    for (int current = 10; current <= 50; current += 10) {
        std::cout << std::format("{:>6} |", current);
        for (double p : pf) std::cout << std::format(" {:>8.2f}", std::sqrt(3.0) * 415 * current * p / 1000);
        std::cout << "  kW\n";
    }
}
