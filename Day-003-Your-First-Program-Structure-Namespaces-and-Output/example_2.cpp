// Day 003 · Your First Program: Structure, Namespaces and Output
// Writing your own namespaces
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>

namespace grid {
    const double nominalVoltage = 230.0;
    const double frequency = 50.0;
    double power(double volts, double amps) { return volts * amps; }
}

namespace grid::us {                       // nested namespace (C++17)
    const double nominalVoltage = 120.0;
    const double frequency = 60.0;
}

int main() {
    std::cout << "India: " << grid::nominalVoltage << " V, " << grid::frequency << " Hz\n";
    std::cout << "USA  : " << grid::us::nominalVoltage << " V, " << grid::us::frequency << " Hz\n";
    std::cout << "power at 10 A: " << grid::power(grid::nominalVoltage, 10) << " W\n";

    using grid::power;                     // bring one name into scope
    std::cout << "using-declaration: " << power(120, 10) << " W\n";
    namespace g = grid::us;                // namespace alias
    std::cout << "alias: " << g::frequency << " Hz\n";
}
