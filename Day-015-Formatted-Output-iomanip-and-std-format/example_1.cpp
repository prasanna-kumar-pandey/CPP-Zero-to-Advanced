// Day 015 · Formatted Output: iomanip and std::format
// A formatted table with iomanip
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iomanip>
#include <iostream>
#include <string>

int main() {
    struct Row { std::string item; int qty; double price; };
    Row rows[] = {{"MCB 32A", 4, 185.0}, {"Copper wire 90m", 1, 2350.5}, {"LED panel", 12, 420.25}};
    std::cout << std::left << std::setw(18) << "Item" << std::right << std::setw(5) << "Qty" << std::setw(12) << "Price" << std::setw(12) << "Total" << '\n';
    std::cout << std::setfill('-') << std::setw(47) << "" << std::setfill(' ') << '\n';
    double grand = 0;
    std::cout << std::fixed << std::setprecision(2);
    for (const auto& r : rows) {
        double t = r.qty * r.price;
        grand += t;
        std::cout << std::left << std::setw(18) << r.item << std::right << std::setw(5) << r.qty << std::setw(12) << r.price << std::setw(12) << t << '\n';
    }
    std::cout << std::setw(47) << grand << '\n';
    std::cout << "hex " << std::hex << 255 << ", padded " << std::dec << std::setw(6) << std::setfill('0') << 42 << '\n';
}
