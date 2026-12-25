// Day 029 · inline, constexpr Functions, Static Locals and Storage Duration
// inline functions and variables in a header-style unit
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>

namespace units {
    inline constexpr double kPi = 3.141592653589793;           // C++17 inline variable: safe in headers
    inline double degToRad(double d) { return d * kPi / 180; }  // inline: may be defined in many .cpp files
    constexpr double kmToMiles(double km) { return km * 0.621371; }
}

namespace {                                                     // anonymous namespace: private to this file
    int helperCalls = 0;
    double helper(double x) { ++helperCalls; return x * 2; }
}

int main() {
    std::cout << "90 deg = " << units::degToRad(90) << " rad\n";
    static_assert(units::kmToMiles(100) > 62);
    std::cout << "helper " << helper(2.5) << ", calls " << helperCalls << '\n';
}
