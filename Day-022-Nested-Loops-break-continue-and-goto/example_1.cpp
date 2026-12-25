// Day 022 · Nested Loops, break, continue and goto
// Multiplication grid and pairs with a given sum
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <format>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::cout << "   |";
    for (int j = 1; j <= 9; ++j) std::cout << std::format("{:4}", j);
    std::cout << "\n---+" << std::string(36, '-') << '\n';
    for (int i = 1; i <= 9; ++i) {
        std::cout << std::format("{:2} |", i);
        for (int j = 1; j <= 9; ++j) std::cout << std::format("{:4}", i * j);
        std::cout << '\n';
    }
    std::vector<int> a{3, 8, 1, 6, 5, 2, 7};
    std::cout << "pairs with sum 9:";
    for (std::size_t i = 0; i < a.size(); ++i)
        for (std::size_t j = i + 1; j < a.size(); ++j)
            if (a[i] + a[j] == 9) std::cout << " (" << a[i] << "," << a[j] << ")";
    std::cout << '\n';
}
