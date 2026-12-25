// Day 062 · OOP Practice Day: A Smart Home Energy Manager
// The same home without the battery: comparing designs through the interface
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <format>
#include <iostream>
#include <memory>
#include <vector>

struct Device {
    virtual ~Device() = default;
    virtual double kwAt(int hour) const = 0;
};
struct Fixed : Device { double kw; int from, to; Fixed(double k, int f, int t) : kw(k), from(f), to(t) {} double kwAt(int h) const override { return (from <= to ? h >= from && h < to : h >= from || h < to) ? kw : 0; } };
struct Shiftable : Device { double kw; int hours; int start; Shiftable(double k, int hrs, int s) : kw(k), hours(hrs), start(s) {} double kwAt(int h) const override { return h >= start && h < start + hours ? kw : 0; } };

double cost(const std::vector<std::unique_ptr<Device>>& ds) {
    double c = 0;
    for (int h = 0; h < 24; ++h) {
        double r = h >= 22 || h < 6 ? 4.0 : h >= 18 ? 9.5 : 6.5;
        for (const auto& d : ds) c += d->kwAt(h) * r;
    }
    return c;
}

int main() {
    for (int start : {19, 14, 2}) {                      // when should the EV charge?
        std::vector<std::unique_ptr<Device>> home;
        home.push_back(std::make_unique<Fixed>(0.15, 0, 24));
        home.push_back(std::make_unique<Fixed>(1.5, 22, 6));
        home.push_back(std::make_unique<Shiftable>(3.3, 3, start));    // EV charger: 3.3 kW for 3 hours
        std::cout << std::format("EV charging from {:02}:00 -> daily cost Rs {:.2f}\n", start, cost(home));
    }
}
