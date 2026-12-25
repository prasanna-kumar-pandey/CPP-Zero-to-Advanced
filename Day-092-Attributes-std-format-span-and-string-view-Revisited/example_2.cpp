// Day 092 · Attributes, std::format, span and string_view Revisited
// std::format: widths, precision, alignment, bases and custom types
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <format>
#include <iostream>
#include <string>
#include <vector>

struct Phasor { double mag, deg; };

template <>
struct std::formatter<Phasor> : std::formatter<std::string> {
    auto format(const Phasor& p, std::format_context& ctx) const {
        return std::formatter<std::string>::format(std::format("{:.1f}∠{:.1f}°", p.mag, p.deg), ctx);
    }
};

int main() {
    std::cout << std::format("{:<10}|{:^10}|{:>10}|\n", "left", "centre", "right");
    std::cout << std::format("{:*^24}\n", " BILL ");
    std::cout << std::format("{:8.2f} {:+.1f} {:e}\n", 2823.625, 3.0, 0.000123);
    std::cout << std::format("dec {0} hex {0:#x} oct {0:o} bin {0:08b}\n", 202);
    std::cout << std::format("{1} before {0}\n", "second", "first");
    std::vector<std::pair<std::string, double>> items{{"Units 245 @ 6.5", 1592.5}, {"Fixed charge", 100}, {"Duty 5%", 84.63}};
    for (const auto& [name, amt] : items) std::cout << std::format("{:<20}{:>10.2f}\n", name, amt);
    std::cout << std::format("voltage {}  current {}\n", Phasor{230, 0}, Phasor{12.4, -36.9});
}
