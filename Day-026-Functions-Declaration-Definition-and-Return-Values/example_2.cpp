// Day 026 · Functions: Declaration, Definition and Return Values
// Returning several values: struct, pair, tuple and structured bindings
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <algorithm>
#include <cmath>
#include <iostream>
#include <tuple>
#include <utility>
#include <vector>

struct Stats { double min, max, mean, stdDev; };

Stats stats(const std::vector<double>& x) {
    Stats s{x[0], x[0], 0, 0};
    double sumSq = 0;
    for (double v : x) { s.min = std::min(s.min, v); s.max = std::max(s.max, v); s.mean += v; sumSq += v * v; }
    s.mean /= static_cast<double>(x.size());
    s.stdDev = std::sqrt(sumSq / static_cast<double>(x.size()) - s.mean * s.mean);
    return s;
}

std::pair<int, int> divide(int a, int b) { return {a / b, a % b}; }

std::tuple<double, double, double> powers(double v, double i, double pf) {
    double s = v * i;
    return {s * pf, s * std::sin(std::acos(pf)), s};
}

int main() {
    auto [mn, mx, mean, sd] = stats({229.5, 231.0, 230.2, 228.7, 232.1});
    std::cout << "min " << mn << " max " << mx << " mean " << mean << " sd " << sd << '\n';
    auto [q, r] = divide(47, 5);
    std::cout << "47 / 5 -> " << q << " remainder " << r << '\n';
    auto [p, reactive, apparent] = powers(230, 10, 0.8);
    std::cout << "P " << p << " W, Q " << reactive << " VAR, S " << apparent << " VA\n";
}
