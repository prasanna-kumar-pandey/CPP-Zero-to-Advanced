// Day 025 · Practice Day: Loop-Based Games and Simulations
// A dice race to 30 with snakes on two squares
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <array>
#include <iostream>
#include <random>
#include <string>

int main() {
    std::mt19937 gen(11);
    std::uniform_int_distribution<int> dice(1, 6);
    std::array<std::string, 2> name{"Riya", "Kabir"};
    std::array<int, 2> pos{0, 0};
    for (int turn = 0;; ++turn) {
        int p = turn % 2, roll = dice(gen);
        pos[p] += roll;
        std::string note;
        if (pos[p] == 13 || pos[p] == 22) { pos[p] -= 8; note = " (snake! -8)"; }
        std::cout << "turn " << turn / 2 + 1 << ": " << name[p] << " rolls " << roll << " -> " << pos[p] << note << '\n';
        if (pos[p] >= 30) { std::cout << name[p] << " wins!\n"; break; }
    }
}
