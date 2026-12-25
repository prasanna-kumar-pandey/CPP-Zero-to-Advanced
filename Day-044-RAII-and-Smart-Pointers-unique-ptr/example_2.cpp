// Day 044 · RAII and Smart Pointers: unique_ptr
// A vector of unique_ptr and polymorphic ownership
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <memory>
#include <vector>

struct Load {
    virtual ~Load() = default;
    virtual double kw() const = 0;
};
struct Motor : Load { double kw() const override { return 7.5 / 0.9; } };
struct Heater : Load { double kw() const override { return 3.0; } };
struct Lights : Load { double kw() const override { return 0.6; } };

int main() {
    std::vector<std::unique_ptr<Load>> loads;
    loads.push_back(std::make_unique<Motor>());
    loads.push_back(std::make_unique<Heater>());
    loads.push_back(std::make_unique<Lights>());
    double total = 0;
    for (const auto& l : loads) total += l->kw();
    std::cout << loads.size() << " loads, total " << total << " kW\n";
    loads.erase(loads.begin() + 1);                        // the heater is deleted automatically
    std::cout << "after removing one: " << loads.size() << " loads\n";
}
