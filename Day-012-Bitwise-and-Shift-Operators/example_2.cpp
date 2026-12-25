// Day 012 · Bitwise and Shift Operators
// A status register: packing breaker and alarm flags into one byte
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <bitset>
#include <cstdint>
#include <iostream>

enum Status : std::uint8_t {
    BreakerClosed = 1u << 0,
    EarthFault = 1u << 1,
    OverCurrent = 1u << 2,
    LowGas = 1u << 3,
    RemoteMode = 1u << 4,
};

void show(std::uint8_t reg) {
    std::cout << std::bitset<8>(reg) << " :";
    if (reg & BreakerClosed) std::cout << " CLOSED"; else std::cout << " OPEN";
    if (reg & EarthFault) std::cout << " EARTH-FAULT";
    if (reg & OverCurrent) std::cout << " OVER-CURRENT";
    if (reg & LowGas) std::cout << " LOW-SF6";
    if (reg & RemoteMode) std::cout << " REMOTE";
    std::cout << '\n';
}

int main() {
    std::uint8_t reg = 0;
    reg |= BreakerClosed | RemoteMode;     show(reg);
    reg |= OverCurrent;                     show(reg);
    reg &= static_cast<std::uint8_t>(~BreakerClosed);   show(reg);   // trip: clear the closed bit
    reg ^= RemoteMode;                      show(reg);   // toggle
    reg &= static_cast<std::uint8_t>(~OverCurrent);     show(reg);   // reset the alarm
}
