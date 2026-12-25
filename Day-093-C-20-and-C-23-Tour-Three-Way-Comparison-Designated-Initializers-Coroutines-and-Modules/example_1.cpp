// Day 093 · C++20 and C++23 Tour: Three-Way Comparison, Designated Initializers, Coroutines and Modules
// Spaceship operator, designated initializers and using enum
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <compare>
#include <iostream>
#include <set>
#include <string>

struct Version {
    int major, minor, patch;
    auto operator<=>(const Version&) const = default;          // all six comparisons, member by member
};

struct PortConfig {
    std::string name = "COM1";
    int baud = 9600;
    char parity = 'N';
    int stopBits = 1;
};

enum class Phase { R, Y, B };

const char* colour(Phase p) {
    switch (p) {
        using enum Phase;                                       // C++20: no need to write Phase:: in every case
        case R: return "red";
        case Y: return "yellow";
        case B: return "blue";
    }
    return "?";
}

int main() {
    Version a{1, 4, 2}, b{1, 10, 0};
    std::cout << std::boolalpha << (a < b) << ' ' << (a == Version{1, 4, 2}) << ' ' << ((a <=> b) < 0) << '\n';
    std::set<Version> releases{{2, 0, 0}, {1, 4, 2}, {1, 10, 0}};
    for (auto v : releases) std::cout << v.major << '.' << v.minor << '.' << v.patch << ' ';
    PortConfig modbus{.name = "COM4", .baud = 19200, .parity = 'E'};    // the rest keep their defaults
    std::cout << '\n' << modbus.name << ' ' << modbus.baud << ' ' << modbus.parity << ' ' << modbus.stopBits << '\n';
    std::cout << colour(Phase::Y) << '\n';
    auto cmp = 2.5 <=> 1.0;
    std::cout << "2.5 <=> 1.0 is greater: " << (cmp > 0) << '\n';
}
