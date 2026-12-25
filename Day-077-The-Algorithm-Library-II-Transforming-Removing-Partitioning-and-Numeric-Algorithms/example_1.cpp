// Day 077 · The Algorithm Library II: Transforming, Removing, Partitioning and Numeric Algorithms
// transform, generate, iota, replace and the erase-remove idiom
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <algorithm>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

void print(const char* label, const std::vector<double>& v) { std::cout << label << ':'; for (double x : v) std::cout << ' ' << x; std::cout << '\n'; }

int main() {
    std::vector<double> kw(6);
    std::iota(kw.begin(), kw.end(), 1.0);                       // 1, 2, 3, ...
    std::vector<double> amps(kw.size());
    std::transform(kw.begin(), kw.end(), amps.begin(), [](double p) { return std::round(p * 1000 / 230 * 100) / 100; });
    print("kW", kw);
    print("amps at 230 V", amps);
    std::mt19937 gen(3);
    std::vector<double> noisy(8);
    std::generate(noisy.begin(), noisy.end(), [&] { return static_cast<double>(std::uniform_int_distribution<int>(-2, 3)(gen)); });
    print("generated", noisy);
    std::replace_if(noisy.begin(), noisy.end(), [](double x) { return x < 0; }, 0.0);
    print("negatives replaced", noisy);
    auto newEnd = std::remove(noisy.begin(), noisy.end(), 0.0);
    std::cout << "after remove: size still " << noisy.size() << ", kept " << newEnd - noisy.begin() << '\n';
    noisy.erase(newEnd, noisy.end());
    print("after erase", noisy);
}
