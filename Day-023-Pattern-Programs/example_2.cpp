// Day 023 · Pattern Programs
// Number patterns: Floyd's triangle, Pascal's triangle and a palindromic pyramid
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <format>
#include <iostream>
#include <string>

int main() {
    int k = 1;
    std::cout << "Floyd's triangle:\n";
    for (int i = 1; i <= 5; ++i) {
        for (int j = 1; j <= i; ++j) std::cout << std::format("{:3}", k++);
        std::cout << '\n';
    }
    std::cout << "Pascal's triangle:\n";
    for (int i = 0; i < 6; ++i) {
        std::cout << std::string(static_cast<std::size_t>((6 - i) * 2), ' ');
        long long c = 1;
        for (int j = 0; j <= i; ++j) { std::cout << std::format("{:4}", c); c = c * (i - j) / (j + 1); }
        std::cout << '\n';
    }
    std::cout << "Palindromic pyramid:\n";
    for (int i = 1; i <= 5; ++i) {
        std::cout << std::string(static_cast<std::size_t>(5 - i), ' ');
        for (int j = 1; j <= i; ++j) std::cout << j;
        for (int j = i - 1; j >= 1; --j) std::cout << j;
        std::cout << '\n';
    }
}
