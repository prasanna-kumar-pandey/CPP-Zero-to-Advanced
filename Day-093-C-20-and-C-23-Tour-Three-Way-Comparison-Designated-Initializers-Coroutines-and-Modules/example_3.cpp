// Day 093 · C++20 and C++23 Tour: Three-Way Comparison, Designated Initializers, Coroutines and Modules
// More modern features: bit_cast, bit operations, lambda templates and contains
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <bit>
#include <cstdint>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    float f = 230.5f;
    auto bits = std::bit_cast<std::uint32_t>(f);              // safe type punning (no UB)
    std::cout << std::hex << "bits of 230.5f: 0x" << bits << std::dec << '\n';
    std::uint32_t mask = 0b1011'0000;
    std::cout << "popcount " << std::popcount(mask) << ", countr_zero " << std::countr_zero(mask) << ", has_single_bit(64) " << std::boolalpha << std::has_single_bit(64u)
              << ", bit_ceil(100) " << std::bit_ceil(100u) << ", rotl(0b10000001, 1) = " << static_cast<int>(std::rotl(std::uint8_t{0b1000'0001}, 1)) << '\n';
    std::cout << "this machine is little-endian: " << (std::endian::native == std::endian::little) << '\n';
    auto sumAll = []<typename T>(const std::vector<T>& v) { T s{}; for (const T& x : v) s += x; return s; };   // lambda template
    std::cout << sumAll(std::vector<int>{1, 2, 3}) << ' ' << sumAll(std::vector<double>{0.5, 0.25}) << '\n';
    std::map<std::string, int> m{{"MCB", 4}};
    std::string file = "load_2026.csv";
    std::cout << m.contains("MCB") << ' ' << file.starts_with("load") << ' ' << file.ends_with(".csv") << '\n';
}
