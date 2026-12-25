// Day 016 · Math Functions and Random Numbers
// The cmath library in action
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <algorithm>
#include <cmath>
#include <format>
#include <iostream>
#include <numbers>
#include <numeric>

int main() {
    using std::numbers::pi;
    std::cout << std::format("sqrt(2)={:.4f} cbrt(27)={} pow(2,10)={} hypot(3,4)={}\n", std::sqrt(2.0), std::cbrt(27.0), std::pow(2, 10), std::hypot(3, 4));
    std::cout << std::format("exp(1)={:.4f} log(e)={} log10(1000)={} log2(1024)={}\n", std::exp(1.0), std::log(std::numbers::e), std::log10(1000.0), std::log2(1024.0));
    std::cout << std::format("sin(30 deg)={:.3f} cos(60 deg)={:.3f} atan2(1,1)={:.4f} rad\n", std::sin(pi / 6), std::cos(pi / 3), std::atan2(1, 1));
    std::cout << std::format("ceil(2.1)={} floor(2.9)={} round(2.5)={} round(-2.5)={} trunc(-2.7)={}\n", std::ceil(2.1), std::floor(2.9), std::round(2.5), std::round(-2.5), std::trunc(-2.7));
    std::cout << std::format("gcd(84,36)={} lcm(4,6)={} clamp(275,180,260)={} lerp(0,10,0.25)={}\n", std::gcd(84, 36), std::lcm(4, 6), std::clamp(275, 180, 260), std::lerp(0.0, 10.0, 0.25));
    std::cout << std::format("isnan(sqrt(-1))={}\n", std::isnan(std::sqrt(-1.0)));
}
