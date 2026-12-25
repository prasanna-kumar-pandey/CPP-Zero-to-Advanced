// Day 091 · constexpr, consteval, constinit and Compile-Time Programming
// constexpr classes and compile-time string processing
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <array>
#include <iostream>
#include <string_view>

struct Resistor {
    double ohms;
    constexpr Resistor operator+(Resistor o) const { return {ohms + o.ohms}; }       // series
    constexpr Resistor operator|(Resistor o) const { return {ohms * o.ohms / (ohms + o.ohms)}; }   // parallel
};

constexpr std::size_t countVowels(std::string_view s) {
    std::size_t n = 0;
    for (char c : s) n += std::string_view("aeiouAEIOU").find(c) != std::string_view::npos;
    return n;
}

constexpr int parseInt(std::string_view s) {
    int v = 0;
    for (char c : s) v = v * 10 + (c - '0');
    return v;
}

int main() {
    constexpr Resistor r1{100}, r2{220}, r3{330};
    constexpr Resistor network = r1 + (r2 | r3);
    static_assert(network.ohms > 231 && network.ohms < 233);
    std::cout << "100 + (220 || 330) = " << network.ohms << " ohm (checked at compile time)\n";
    static_assert(countVowels("Kurukshetra") == 4);
    constexpr int baud = parseInt("115200");
    std::array<char, baud / 10000> buffer{};                 // size from a parsed string
    std::cout << "buffer size " << buffer.size() << '\n';
}
