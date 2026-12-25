// Day 063 · Function Templates and Argument Deduction
// A generic statistics toolkit for any numeric container
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <array>
#include <cmath>
#include <iostream>
#include <list>
#include <vector>

template <typename Range>
double mean(const Range& r) {
    double s = 0;
    std::size_t n = 0;
    for (const auto& x : r) { s += static_cast<double>(x); ++n; }
    return n ? s / static_cast<double>(n) : 0;
}

template <typename Range>
double stdDev(const Range& r) {
    double m = mean(r), s = 0;
    std::size_t n = 0;
    for (const auto& x : r) { s += (static_cast<double>(x) - m) * (static_cast<double>(x) - m); ++n; }
    return n ? std::sqrt(s / static_cast<double>(n)) : 0;
}

int main() {
    std::vector<double> volts{229.5, 231.0, 230.2, 228.7, 232.1};
    std::array<int, 5> marks{72, 88, 95, 61, 79};
    std::list<float> freq{49.98f, 50.01f, 50.03f};
    std::cout << "volts mean " << mean(volts) << " sd " << stdDev(volts) << '\n';
    std::cout << "marks mean " << mean(marks) << " sd " << stdDev(marks) << '\n';
    std::cout << "freq  mean " << mean(freq) << " sd " << stdDev(freq) << '\n';
}
