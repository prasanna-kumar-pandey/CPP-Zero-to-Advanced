// Day 060 · RTTI: dynamic_cast and typeid, and Alternatives with std::variant
// dynamic_cast for safe downcasting
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <memory>
#include <string>
#include <typeinfo>
#include <vector>

struct Device { virtual ~Device() = default; virtual std::string name() const = 0; };
struct Inverter : Device { std::string name() const override { return "inverter"; } double efficiency = 0.97; };
struct Battery : Device { std::string name() const override { return "battery"; } double soc = 64; void balance() { std::cout << "    balancing cells\n"; } };

int main() {
    std::vector<std::unique_ptr<Device>> site;
    site.push_back(std::make_unique<Inverter>());
    site.push_back(std::make_unique<Battery>());
    site.push_back(std::make_unique<Inverter>());
    for (const auto& d : site) {
        std::cout << d->name() << " (typeid name " << typeid(*d).name() << ")\n";
        if (auto* b = dynamic_cast<Battery*>(d.get())) {
            std::cout << "    battery SoC " << b->soc << "%\n";
            b->balance();
        } else if (auto* inv = dynamic_cast<Inverter*>(d.get())) {
            std::cout << "    efficiency " << inv->efficiency << '\n';
        }
    }
    try {
        Device& ref = *site[0];
        (void)dynamic_cast<Battery&>(ref);                 // reference version throws on failure
    } catch (const std::bad_cast&) {
        std::cout << "bad_cast: the first device is not a battery\n";
    }
}
