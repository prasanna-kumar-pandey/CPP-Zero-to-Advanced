// Day 001 · What is C++ and Why Learn It
// A taste of what modern C++ can do
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <format>
#include <iostream>
#include <map>
#include <memory>
#include <string>

struct Appliance {
    std::string name;
    double watts;
    double hoursPerDay;
    double monthlyKwh() const { return watts * hoursPerDay * 30 / 1000; }
};

int main() {
    std::map<std::string, std::unique_ptr<Appliance>> home;           // automatic memory management
    home["fan"] = std::make_unique<Appliance>(Appliance{"Ceiling fan", 75, 10});
    home["fridge"] = std::make_unique<Appliance>(Appliance{"Refrigerator", 150, 24});
    home["ac"] = std::make_unique<Appliance>(Appliance{"Air conditioner", 1500, 5});

    double total = 0;
    for (const auto& [key, a] : home) {                              // structured bindings (C++17)
        std::cout << std::format("{:<16} {:>7.1f} kWh/month\n", a->name, a->monthlyKwh());
        total += a->monthlyKwh();
    }
    auto bill = [](double units) { return units <= 100 ? units * 3 : 300 + (units - 100) * 6.5; };   // lambda
    std::cout << std::format("total {:.1f} kWh -> bill Rs {:.2f}\n", total, bill(total));
}
