// Day 078 · Function Objects, std::function, std::bind and std::invoke
// std::function: a table of commands and a callback list
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <cmath>
#include <functional>
#include <iostream>
#include <map>
#include <string>
#include <vector>

double addTax(double x) { return x * 1.18; }
struct Discount { double pct; double operator()(double x) const { return x * (1 - pct / 100); } };

int main() {
    std::map<std::string, std::function<double(double)>> ops{
        {"tax", addTax},                                   // function pointer
        {"festive", Discount{10}},                         // function object
        {"round", [](double x) { return std::round(x); }}, // lambda
    };
    double price = 1999;
    for (const char* step : {"festive", "tax", "round"}) {
        price = ops.at(step)(price);
        std::cout << step << " -> " << price << '\n';
    }
    std::vector<std::function<void(double)>> onFrequency;
    onFrequency.emplace_back([](double f) { if (f < 49.8) std::cout << "  shed load at " << f << " Hz\n"; });
    onFrequency.emplace_back([](double f) { std::cout << "  log " << f << " Hz\n"; });
    for (double f : {50.01, 49.72}) for (auto& cb : onFrequency) cb(f);
}
