// Day 090 · The random Library
// Checking a distribution with a histogram
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <map>
#include <random>
#include <string>

int main() {
    std::mt19937 gen(7);
    std::normal_distribution<double> load(50.0, 10.0);              // kW, mean 50, sd 10
    std::map<int, int> bins;
    for (int i = 0; i < 20'000; ++i) bins[static_cast<int>(load(gen)) / 10 * 10]++;
    for (const auto& [b, n] : bins) if (n > 100) std::cout << b << "-" << b + 9 << " kW | " << std::string(static_cast<std::size_t>(n / 150), '#') << ' ' << n << '\n';
    std::poisson_distribution<int> calls(3.0);                       // complaints per hour
    int zeroHours = 0;
    for (int i = 0; i < 10'000; ++i) zeroHours += calls(gen) == 0;
    std::cout << "hours with no complaints: " << zeroHours / 100.0 << "% (theory e^-3 = 4.98%)\n";
}
