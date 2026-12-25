// Day 004 · How C++ Becomes a Program: Preprocessor, Compiler and Linker
// The main program, compiled and linked together
// Compile: g++ main.cpp energy.cpp -o energy
#include <iostream>
#include "energy.h"

int main() {
    double units = energyKwh(1500, 5) * 30 + energyKwh(150, 24) * 30;   // AC + fridge for a month
    std::cout << "monthly units: " << units << " kWh, bill Rs " << billRupees(units) << '\n';
    std::cout << "built from two translation units: main.cpp and energy.cpp\n";
    std::cout << "try: g++ -c energy.cpp  then  g++ main.cpp energy.o -o energy\n";
}
