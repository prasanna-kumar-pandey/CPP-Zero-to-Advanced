// Day 017 · Practice Day: Small Programs with the Basics
// Engineering unit converter
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
// Input: 3 7.5
#include <cmath>
#include <format>
#include <iostream>

int main() {
    std::cout << "1 kW -> HP   2 HP -> kW   3 kWh -> MJ   4 C -> F   5 power ratio -> dB\nchoice and value: ";
    int choice;
    double v;
    if (!(std::cin >> choice >> v)) { std::cout << "\ninvalid input\n"; return 1; }
    std::cout << '\n';
    if (choice == 1) std::cout << std::format("{} kW = {:.3f} HP\n", v, v / 0.7457);
    else if (choice == 2) std::cout << std::format("{} HP = {:.3f} kW\n", v, v * 0.7457);
    else if (choice == 3) std::cout << std::format("{} kWh = {:.2f} MJ\n", v, v * 3.6);
    else if (choice == 4) std::cout << std::format("{} C = {:.1f} F\n", v, v * 9 / 5 + 32);
    else if (choice == 5) std::cout << std::format("power ratio {} = {:.2f} dB\n", v, 10 * std::log10(v));
    else std::cout << "unknown choice\n";
}
