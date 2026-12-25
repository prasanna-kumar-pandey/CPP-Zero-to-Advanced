// Day 028 · Default Arguments and Function Overloading
// A small overloaded formatting toolkit
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <format>
#include <iostream>
#include <string>
#include <vector>

std::string fmt(int x) { return std::to_string(x); }
std::string fmt(double x, int precision = 2) { return std::format("{:.{}f}", x, precision); }
std::string fmt(bool b) { return b ? "yes" : "no"; }
std::string fmt(const std::vector<double>& v) {
    std::string s = "[";
    for (std::size_t i = 0; i < v.size(); ++i) s += (i ? ", " : "") + fmt(v[i], 1);
    return s + "]";
}

int main() {
    std::cout << fmt(42) << " | " << fmt(3.14159) << " | " << fmt(3.14159, 4) << " | " << fmt(true) << " | " << fmt(std::vector{1.25, 2.5, 3.75}) << '\n';
}
