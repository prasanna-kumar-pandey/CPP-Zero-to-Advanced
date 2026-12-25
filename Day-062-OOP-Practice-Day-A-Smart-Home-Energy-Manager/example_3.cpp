// Day 062 · OOP Practice Day: A Smart Home Energy Manager
// Writing the appliance list to a report with operator<< chains
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <string>
#include <vector>

struct Appliance { std::string name; double watts; double hours; };

std::ostream& operator<<(std::ostream& os, const Appliance& a) {
    return os << a.name << " (" << a.watts << " W x " << a.hours << " h = " << a.watts * a.hours / 1000 << " kWh/day)";
}

std::ostream& operator<<(std::ostream& os, const std::vector<Appliance>& list) {
    double total = 0;
    for (const auto& a : list) { os << "  " << a << '\n'; total += a.watts * a.hours / 1000; }
    return os << "  total " << total << " kWh/day, about " << total * 30 << " kWh/month";
}

int main() {
    std::vector<Appliance> home{{"Fridge", 150, 24}, {"Fan", 75, 10}, {"TV", 120, 4}, {"Laptop", 65, 6}};
    std::cout << "Home appliances:\n" << home << '\n';
}
