// Day 059 · Multiple Inheritance, the Diamond and Virtual Inheritance
// Resolving name clashes between two bases
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>

struct Display { void reset() { std::cout << "  display cleared\n"; } int brightness = 70; };
struct Counter { void reset() { std::cout << "  counter zeroed\n"; } int count = 12; };

struct EnergyMeter : Display, Counter {
    void reset() {                         // one function that decides what reset means
        Display::reset();
        Counter::reset();
    }
};

int main() {
    EnergyMeter m;
    m.Display::reset();                    // qualify to pick one base
    std::cout << "brightness " << m.brightness << ", count " << m.count << '\n';
    m.reset();
}
