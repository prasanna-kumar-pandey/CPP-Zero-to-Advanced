// Day 025 · Practice Day: Loop-Based Games and Simulations
// Number guessing game
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
// Input: 50
// Input: 25
// Input: 12
// Input: 6
// Input: 9
// Input: 7
// Input: 8
#include <iostream>
#include <random>

int main() {
    std::mt19937 gen(7);                                  // std::random_device{}() for a different number every run
    int secret = std::uniform_int_distribution<int>(1, 100)(gen);
    int tries = 0, lo = 1, hi = 100, g;
    std::cout << "Guess my number (1-100)\n";
    while (std::cin >> g) {
        ++tries;
        if (g == secret) { std::cout << g << ": correct in " << tries << " tries!\n"; return 0; }
        (g < secret ? lo : hi) = g < secret ? g + 1 : g - 1;
        std::cout << g << ": too " << (g < secret ? "low" : "high") << " (range " << lo << "-" << hi << ")\n";
    }
    std::cout << "gave up, it was " << secret << '\n';
}
