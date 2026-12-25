// Day 015 · Formatted Output: iomanip and std::format
// An electricity bill printed with std::format
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <algorithm>
#include <format>
#include <iostream>
#include <string>

int main() {
    double units = 432;
    double slabs[][3] = {{0, 100, 3.0}, {100, 300, 5.5}, {300, 1e9, 7.8}};
    std::cout << std::format("{:=^44}\n{:^44}\n{:=^44}\n", "", "ELECTRICITY BILL - NOV 2026", "");
    double energy = 0;
    for (auto& s : slabs) {
        if (units <= s[0]) break;
        double u = std::min(units, s[1]) - s[0];
        energy += u * s[2];
        std::cout << std::format("  {:>4.0f} - {:<6} {:>6.0f} units x {:4.2f} = {:>9.2f}\n", s[0] + 1, s[1] > 1e8 ? "above" : std::to_string(static_cast<int>(s[1])), u, s[2], u * s[2]);
    }
    double fixedCharge = 120, duty = energy * 0.05;
    std::cout << std::format("  {:<30}{:>12.2f}\n  {:<30}{:>12.2f}\n  {:<30}{:>12.2f}\n", "energy charges", energy, "fixed charge", fixedCharge, "electricity duty 5%", duty);
    std::cout << std::format("{:-^44}\n  {:<30}{:>12.2f}\n", "", "TOTAL PAYABLE (Rs)", energy + fixedCharge + duty);
}
