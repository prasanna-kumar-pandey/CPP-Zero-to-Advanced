// Day 009 · Type Conversions and the Four C++ Casts
// Converting between strings and numbers
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <charconv>
#include <iostream>
#include <stdexcept>
#include <string>

int main() {
    std::string s = "2026";
    int year = std::stoi(s);
    double volts = std::stod("231.75");
    std::string back = std::to_string(year + 1) + " / " + std::to_string(volts);
    std::cout << year << ' ' << volts << " -> \"" << back << "\"\n";

    try {
        std::stoi("abc");
    } catch (const std::invalid_argument&) {
        std::cout << "stoi(\"abc\") throws std::invalid_argument\n";
    }
    std::size_t used = 0;
    int partial = std::stoi("42kV", &used);
    std::cout << "stoi(\"42kV\") = " << partial << ", used " << used << " characters\n";

    const char text[] = "1450rpm";
    int rpm = 0;
    auto [ptr, ec] = std::from_chars(text, text + sizeof text - 1, rpm);   // fast, no exceptions
    std::cout << "from_chars -> " << rpm << ", ok " << (ec == std::errc{}) << ", rest \"" << ptr << "\"\n";
}
