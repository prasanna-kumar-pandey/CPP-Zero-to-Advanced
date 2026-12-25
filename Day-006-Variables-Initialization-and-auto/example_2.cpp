// Day 006 · Variables, Initialization and auto
// auto and type deduction
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <map>
#include <string>
#include <typeinfo>
#include <vector>

int main() {
    auto count = 10;                 // int
    auto voltage = 230.5;            // double
    auto letter = 'R';               // char
    auto big = 10'000'000'000LL;     // long long
    auto name = std::string{"feeder-7"};
    std::cout << typeid(count).name() << ' ' << typeid(voltage).name() << ' ' << typeid(letter).name() << ' ' << typeid(big).name() << "  (compiler's short names)\n";

    std::map<std::string, std::vector<double>> readings{{"R", {230.1, 231.0}}, {"Y", {229.4}}};
    for (auto it = readings.begin(); it != readings.end(); ++it)       // much shorter than the full iterator type
        std::cout << it->first << " has " << it->second.size() << " readings\n";

    const auto& ref = name;          // keep const and reference explicitly
    std::cout << name << " via const auto& -> " << ref << '\n';
}
