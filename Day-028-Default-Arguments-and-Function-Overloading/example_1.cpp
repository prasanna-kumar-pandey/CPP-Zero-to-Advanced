// Day 028 · Default Arguments and Function Overloading
// Default arguments
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <string>

void logReading(const std::string& meter, double value, const std::string& unit = "kWh", int decimals = 2) {
    std::cout << meter << ": " << std::fixed;
    std::cout.precision(decimals);
    std::cout << value << ' ' << unit << '\n';
}

double emi(double principal, double annualRate = 8.5, int months = 60);

int main() {
    logReading("EM-01", 1520.456);
    logReading("EM-02", 230.12345, "V");
    logReading("EM-03", 49.98765, "Hz", 3);
    std::cout.precision(2);
    std::cout << "EMI default terms: " << emi(500000) << ", 24 months at 10%: " << emi(500000, 10, 24) << '\n';
}

double emi(double p, double annualRate, int months) {      // defaults NOT repeated here
    double r = annualRate / 1200, f = 1;
    for (int i = 0; i < months; ++i) f *= 1 + r;
    return p * r * f / (f - 1);
}
