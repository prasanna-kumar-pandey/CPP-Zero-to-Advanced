// Day 061 · enum class, Nested Types, Composition and Aggregation
// enum class with switch, using enum and conversion helpers
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <array>
#include <cstdint>
#include <iostream>
#include <string_view>

enum class Tariff : std::uint8_t { Domestic, Commercial, Industrial, Agriculture };

constexpr std::array<std::string_view, 4> kNames{"Domestic", "Commercial", "Industrial", "Agriculture"};
constexpr std::string_view name(Tariff t) { return kNames[static_cast<std::size_t>(t)]; }

double bill(Tariff t, double units) {
    switch (t) {
        using enum Tariff;                        // C++20: no need to write Tariff:: in every case
        case Domestic: return 100 + units * 4.5;
        case Commercial: return 250 + units * 7.8;
        case Industrial: return 1200 + units * 6.9;
        case Agriculture: return units * 1.2;
    }
    return 0;
}

int main() {
    for (int i = 0; i < 4; ++i) {
        auto t = static_cast<Tariff>(i);
        std::cout << name(t) << ": 500 units -> Rs " << bill(t, 500) << '\n';
    }
    // if (Tariff::Domestic == 0) {}   error: no comparison between enum class and int
    std::cout << "sizeof(Tariff) = " << sizeof(Tariff) << " byte\n";
}
