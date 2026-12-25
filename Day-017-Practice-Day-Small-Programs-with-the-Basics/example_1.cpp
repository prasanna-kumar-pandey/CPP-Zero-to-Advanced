// Day 017 · Practice Day: Small Programs with the Basics
// EMI calculator with the first months of the schedule
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
// Input: 800000 9.5 60
#include <cmath>
#include <format>
#include <iostream>

int main() {
    double principal, annualRate;
    int months;
    std::cout << "loan amount, annual rate %, months: ";
    std::cin >> principal >> annualRate >> months;
    double r = annualRate / 12 / 100;
    double emi = principal * r * std::pow(1 + r, months) / (std::pow(1 + r, months) - 1);
    std::cout << std::format("\nEMI = Rs {:.2f}, total paid Rs {:.2f}, interest Rs {:.2f}\n", emi, emi * months, emi * months - principal);
    std::cout << std::format("{:>5} {:>12} {:>12} {:>14}\n", "month", "interest", "principal", "balance");
    double balance = principal;
    for (int m = 1; m <= 5; ++m) {
        double interest = balance * r, part = emi - interest;
        balance -= part;
        std::cout << std::format("{:>5} {:>12.2f} {:>12.2f} {:>14.2f}\n", m, interest, part, balance);
    }
}
