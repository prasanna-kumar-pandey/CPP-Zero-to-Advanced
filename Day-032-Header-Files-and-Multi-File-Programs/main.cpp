// Day 032 · Header Files and Multi-File Programs
// The main program using both modules
// Compile: g++ main.cpp meter.cpp billing.cpp -o app
#include <iostream>
#include "billing.h"
#include "meter.h"

int main() {
    std::vector<grid::Reading> readings{{"EM-01", 85.5}, {"EM-02", 240.0}, {"EM-03", 132.25}};
    std::cout << grid::summary(readings) << '\n';
    for (const auto& r : readings) std::cout << "  " << r.meterId << " -> Rs " << billing::billFor(r.kwh) << '\n';
    std::cout << "total billing Rs " << billing::totalBilling(readings) << '\n';
}
