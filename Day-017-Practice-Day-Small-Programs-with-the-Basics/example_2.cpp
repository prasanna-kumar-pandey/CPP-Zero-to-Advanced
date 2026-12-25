// Day 017 · Practice Day: Small Programs with the Basics
// Three-phase motor calculator
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
// Input: 415 11 0.86 0.91
#include <cmath>
#include <format>
#include <iostream>

int main() {
    double vLine, outputKw, pf, efficiency;
    std::cout << "line voltage, motor output kW, power factor, efficiency: ";
    std::cin >> vLine >> outputKw >> pf >> efficiency;
    double inputKw = outputKw / efficiency;
    double current = inputKw * 1000 / (std::sqrt(3.0) * vLine * pf);
    double kva = inputKw / pf, kvar = std::sqrt(kva * kva - inputKw * inputKw);
    double capKvar = inputKw * (std::tan(std::acos(pf)) - std::tan(std::acos(0.95)));
    std::cout << std::format("\ninput power {:.2f} kW, apparent power {:.2f} kVA, reactive {:.2f} kVAR\n", inputKw, kva, kvar);
    std::cout << std::format("line current {:.2f} A, losses {:.2f} kW\n", current, inputKw - outputKw);
    std::cout << std::format("capacitor needed to raise pf to 0.95: {:.2f} kVAR\n", capKvar);
}
