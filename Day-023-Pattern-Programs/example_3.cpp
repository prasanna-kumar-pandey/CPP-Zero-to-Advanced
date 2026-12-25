// Day 023 · Pattern Programs
// Letter pyramid, checkerboard and a number spiral
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <format>
#include <iostream>
#include <string>
#include <vector>

int main() {
    for (int i = 0; i < 5; ++i) {
        std::string row(static_cast<std::size_t>(4 - i), ' ');
        for (char c = 'A'; c <= 'A' + i; ++c) row += c;
        for (char c = static_cast<char>('A' + i - 1); c >= 'A'; --c) row += c;
        std::cout << row << '\n';
    }
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 8; ++c) std::cout << ((r + c) % 2 == 0 ? "##" : "  ");
        std::cout << '\n';
    }
    const int n = 5;
    std::vector<std::vector<int>> s(n, std::vector<int>(n));
    int v = 1, top = 0, bottom = n - 1, left = 0, right = n - 1;
    while (v <= n * n) {
        for (int c = left; c <= right; ++c) s[top][c] = v++;
        ++top;
        for (int r = top; r <= bottom; ++r) s[r][right] = v++;
        --right;
        for (int c = right; c >= left; --c) s[bottom][c] = v++;
        --bottom;
        for (int r = bottom; r >= top; --r) s[r][left] = v++;
        ++left;
    }
    for (const auto& row : s) { for (int x : row) std::cout << std::format("{:3}", x); std::cout << '\n'; }
}
