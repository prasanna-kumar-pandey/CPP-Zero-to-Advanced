// Day 026 · Functions: Declaration, Definition and Return Values
// auto return types, trailing return types and functions calling functions
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>

auto square(double x) { return x * x; }                       // deduced: double
auto cube(double x) -> double { return x * square(x); }       // trailing return type

double energyKwh(double watts, double hours) { return watts * hours / 1000; }
double monthlyBill(double units) { return units <= 100 ? units * 3 : 300 + (units - 100) * 6.5; }
double applianceBill(double watts, double hoursPerDay) { return monthlyBill(energyKwh(watts, hoursPerDay) * 30); }

int main() {
    std::cout << "square(1.5) = " << square(1.5) << ", cube(2) = " << cube(2) << '\n';
    std::cout << "AC 1.5 kW for 6 h/day alone costs Rs " << applianceBill(1500, 6) << " per month\n";
}
