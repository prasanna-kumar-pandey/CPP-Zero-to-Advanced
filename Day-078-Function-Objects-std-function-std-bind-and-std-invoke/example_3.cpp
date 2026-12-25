// Day 078 · Function Objects, std::function, std::bind and std::invoke
// std::invoke, member pointers, bind_front and not_fn
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

struct Meter {
    std::string id;
    double kwh;
    double bill(double rate) const { return kwh * rate; }
    bool heavy() const { return kwh > 200; }
};

double tariff(double fixed, double rate, double units) { return fixed + rate * units; }

int main() {
    Meter m{"EM-3", 245};
    std::cout << "invoke a member function: " << std::invoke(&Meter::bill, m, 6.5) << '\n';
    std::cout << "invoke a data member: " << std::invoke(&Meter::kwh, m) << '\n';
    auto domestic = std::bind_front(tariff, 100.0, 4.5);           // fix the first two arguments
    std::cout << "domestic tariff for 300 units: " << domestic(300) << '\n';
    using namespace std::placeholders;
    auto perUnitOnly = std::bind(tariff, 0.0, _1, 200.0);          // old style: placeholders
    std::cout << "rate 7 for 200 units, no fixed charge: " << perUnitOnly(7.0) << '\n';
    std::vector<Meter> meters{{"EM-1", 120}, {"EM-2", 340}, {"EM-3", 245}, {"EM-4", 80}};
    auto light = std::count_if(meters.begin(), meters.end(), std::not_fn(std::mem_fn(&Meter::heavy)));
    std::cout << light << " light consumers\n";
}
