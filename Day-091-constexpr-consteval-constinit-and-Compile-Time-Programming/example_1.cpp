// Day 091 · constexpr, consteval, constinit and Compile-Time Programming
// A compile-time lookup table: a CRC-8 table and a sine table
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <array>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <numbers>

constexpr std::array<std::uint8_t, 256> makeCrc8Table() {
    std::array<std::uint8_t, 256> t{};
    for (int i = 0; i < 256; ++i) {
        std::uint8_t c = static_cast<std::uint8_t>(i);
        for (int b = 0; b < 8; ++b) c = static_cast<std::uint8_t>((c & 0x80) ? (c << 1) ^ 0x07 : c << 1);
        t[static_cast<std::size_t>(i)] = c;
    }
    return t;
}
constexpr auto crcTable = makeCrc8Table();                       // computed by the compiler

constexpr std::uint8_t crc8(const char* s) {
    std::uint8_t crc = 0;
    for (; *s; ++s) crc = crcTable[crc ^ static_cast<std::uint8_t>(*s)];
    return crc;
}

constexpr double taylorSin(double x) {                            // std::sin is not constexpr in C++20
    double term = x, sum = x;
    for (int n = 1; n < 10; ++n) { term *= -x * x / ((2 * n) * (2 * n + 1)); sum += term; }
    return sum;
}

int main() {
    static_assert(crc8("123456789") == 0xF4, "CRC-8 check value");
    constexpr auto c = crc8("V=230;I=12");
    std::cout << "crc of the frame: 0x" << std::hex << static_cast<int>(c) << std::dec << '\n';
    constexpr std::array<double, 5> sines{taylorSin(0), taylorSin(std::numbers::pi / 6), taylorSin(std::numbers::pi / 4), taylorSin(std::numbers::pi / 3), taylorSin(std::numbers::pi / 2)};
    for (double s : sines) std::cout << s << ' ';
    std::cout << "\nmatches std::sin(pi/6): " << std::boolalpha << (std::abs(sines[1] - std::sin(std::numbers::pi / 6)) < 1e-12) << '\n';
}
