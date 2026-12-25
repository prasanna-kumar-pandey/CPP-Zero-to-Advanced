// Day 103 · Low-Level C++: Unions, Bit-Fields, volatile, Placement new and Alignment
// A status register with bit-fields and a manual bit-mask version
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <cstdint>
#include <iostream>

struct StatusBits {
    std::uint8_t gridOk : 1;
    std::uint8_t batteryCharging : 1;
    std::uint8_t inverterFault : 1;
    std::uint8_t mode : 2;            // 0..3
    std::uint8_t reserved : 3;
};

namespace reg {
constexpr std::uint8_t GRID_OK = 1u << 0, CHARGING = 1u << 1, FAULT = 1u << 2, MODE_SHIFT = 3, MODE_MASK = 0b11u << MODE_SHIFT;
}

int main() {
    StatusBits s{};
    s.gridOk = 1;
    s.mode = 2;
    std::cout << "sizeof(StatusBits) = " << sizeof(StatusBits) << " byte, mode " << static_cast<int>(s.mode) << ", fault " << static_cast<int>(s.inverterFault) << '\n';
    std::uint8_t r = 0;                                           // the portable way for real registers and protocols
    r |= reg::GRID_OK;
    r = static_cast<std::uint8_t>((r & ~reg::MODE_MASK) | (2u << reg::MODE_SHIFT));
    r |= reg::FAULT;
    std::cout << "register 0x" << std::hex << static_cast<int>(r) << std::dec << ": grid " << ((r & reg::GRID_OK) != 0) << ", fault " << ((r & reg::FAULT) != 0)
              << ", mode " << ((r & reg::MODE_MASK) >> reg::MODE_SHIFT) << '\n';
    r = static_cast<std::uint8_t>(r & ~reg::FAULT);               // clear the fault bit
    std::cout << "after clearing the fault: 0x" << std::hex << static_cast<int>(r) << std::dec << '\n';
}
