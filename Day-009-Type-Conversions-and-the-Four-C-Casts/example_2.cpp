// Day 009 · Type Conversions and the Four C++ Casts
// static_cast, const_cast, reinterpret_cast and bit_cast
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <bit>
#include <cstdint>
#include <iostream>

void printLabel(char* text) { std::cout << "label: " << text << '\n'; }    // old API without const

int main() {
    double marks = 87.6;
    int rounded = static_cast<int>(marks + 0.5);
    std::cout << "static_cast rounding: " << rounded << '\n';

    enum class Phase { R = 1, Y, B };
    Phase p = static_cast<Phase>(2);
    std::cout << "int 2 as Phase -> " << static_cast<int>(p) << " (Y)\n";

    const char msg[] = "feeder-12";
    printLabel(const_cast<char*>(msg));          // ok only because printLabel does not modify it

    float f = 1.0f;
    auto bits = std::bit_cast<std::uint32_t>(f);  // see the IEEE-754 bits safely
    std::cout << std::hex << "bits of 1.0f: 0x" << bits << std::dec << '\n';

    std::uint32_t value = 0x01020304;
    auto* bytes = reinterpret_cast<unsigned char*>(&value);    // inspect memory byte by byte
    std::cout << "first byte in memory: " << static_cast<int>(bytes[0]) << (bytes[0] == 4 ? " -> little-endian machine\n" : " -> big-endian machine\n");
}
