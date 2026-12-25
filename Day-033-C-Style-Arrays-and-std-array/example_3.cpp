// Day 033 · C-Style Arrays and std::array
// Passing arrays to functions safely with std::span (C++20)
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <array>
#include <iostream>
#include <span>
#include <vector>

double total(std::span<const double> values) {           // accepts C arrays, std::array and std::vector
    double s = 0;
    for (double v : values) s += v;
    return s;
}

void scale(std::span<double> values, double k) { for (double& v : values) v *= k; }

int main() {
    double cArray[] = {1.5, 2.5, 3.0};
    std::array<double, 4> stdArray{10, 20, 30, 40};
    std::vector<double> vec{0.25, 0.75};
    std::cout << total(cArray) << ' ' << total(stdArray) << ' ' << total(vec) << '\n';
    scale(stdArray, 0.1);
    std::cout << "scaled std::array total " << total(stdArray) << '\n';
    std::span<double> firstTwo(stdArray.data(), 2);       // a view of part of an array
    std::cout << "first two: " << firstTwo[0] << ' ' << firstTwo[1] << ", subspan total " << total(std::span(stdArray).subspan(2)) << '\n';
}
