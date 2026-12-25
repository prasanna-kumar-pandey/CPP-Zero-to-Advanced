// Day 023 · Pattern Programs
// Star patterns: pyramid, diamond, hollow box and hourglass
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <string>

int main() {
    int n = 5;
    std::cout << "Pyramid:\n";
    for (int i = 1; i <= n; ++i) std::cout << std::string(static_cast<std::size_t>(n - i), ' ') << std::string(static_cast<std::size_t>(2 * i - 1), '*') << '\n';
    std::cout << "Diamond:\n";
    for (int i = 1; i <= n; ++i) { std::cout << std::string(static_cast<std::size_t>(n - i), ' '); for (int k = 0; k < i; ++k) std::cout << "* "; std::cout << '\n'; }
    for (int i = n - 1; i >= 1; --i) { std::cout << std::string(static_cast<std::size_t>(n - i), ' '); for (int k = 0; k < i; ++k) std::cout << "* "; std::cout << '\n'; }
    std::cout << "Hollow box:\n";
    for (int r = 1; r <= 4; ++r) {
        for (int c = 1; c <= 10; ++c) std::cout << (r == 1 || r == 4 || c == 1 || c == 10 ? '#' : ' ');
        std::cout << '\n';
    }
    std::cout << "Hourglass:\n";
    for (int i = n; i >= 1; --i) std::cout << std::string(static_cast<std::size_t>(n - i), ' ') << std::string(static_cast<std::size_t>(2 * i - 1), '*') << '\n';
    for (int i = 2; i <= n; ++i) std::cout << std::string(static_cast<std::size_t>(n - i), ' ') << std::string(static_cast<std::size_t>(2 * i - 1), '*') << '\n';
}
