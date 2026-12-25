// Day 007 · Fundamental Data Types and Their Limits
// Choosing the right type for engineering data
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <cstdint>
#include <iostream>

int main() {
    std::uint16_t adcReading = 3071;          // a 12-bit ADC value fits in 16 bits
    double vRef = 3.3;
    double volts = adcReading * vRef / 4095;
    std::uint64_t energyWh = 12'345'678'901ULL;  // lifetime meter energy can exceed 32 bits
    bool breakerClosed = true;
    char phase = 'R';
    std::cout << "ADC " << adcReading << " -> " << volts << " V\n";
    std::cout << "lifetime energy " << energyWh / 1000.0 << " kWh\n";
    std::cout << "breaker closed: " << breakerClosed << ", phase " << phase << '\n';
    std::cout << "sizes: uint16_t " << sizeof adcReading << ", uint64_t " << sizeof energyWh << ", bool " << sizeof breakerClosed << '\n';
}
