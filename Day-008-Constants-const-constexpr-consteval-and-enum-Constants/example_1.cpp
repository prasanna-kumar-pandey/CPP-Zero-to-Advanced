// Day 008 · Constants: const, constexpr, consteval and enum Constants
// const vs constexpr
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <array>
#include <iostream>
#include <numbers>

constexpr int kPhases = 3;
constexpr double kNominal = 230.0;

constexpr double lineVoltage(double phaseVoltage) { return phaseVoltage * 1.7320508075688772; }

int main() {
    const int fromUser = 7;                        // const: may be set at run time
    constexpr double vLine = lineVoltage(kNominal); // computed by the compiler
    static_assert(kPhases == 3, "three-phase system expected");
    std::array<double, kPhases> currents{12.5, 11.8, 13.1};   // constexpr can size an array
    std::cout << "V line = " << vLine << " V, phases " << currents.size() << ", user value " << fromUser << '\n';
    std::cout << "pi from <numbers>: " << std::numbers::pi << ", e: " << std::numbers::e << '\n';
    // kNominal = 240;   error: assignment of read-only variable
}
