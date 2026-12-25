// Day 109 · C++ Idioms: pImpl, Type Erasure, Scope Guards and NVI
// NVI: the base class controls the algorithm, derived classes fill in steps
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class Protection {
public:
    virtual ~Protection() = default;
    bool check(double amps) {                         // public, NOT virtual: always validates and logs
        if (amps < 0) throw std::invalid_argument("negative current");
        bool trip = shouldTrip(amps);
        std::cout << name() << " at " << amps << " A -> " << (trip ? "TRIP" : "ok") << '\n';
        return trip;
    }
private:
    virtual bool shouldTrip(double amps) const = 0;   // private virtual hooks
    virtual std::string name() const = 0;
};

class Instantaneous : public Protection {
    bool shouldTrip(double a) const override { return a > 400; }
    std::string name() const override { return "instantaneous"; }
};

class Thermal : public Protection {
    mutable double heat_ = 0;
    bool shouldTrip(double a) const override { heat_ = heat_ * 0.5 + a * a / 10000; return heat_ > 8; }
    std::string name() const override { return "thermal"; }
};

int main() {
    std::vector<std::unique_ptr<Protection>> relays;
    relays.push_back(std::make_unique<Instantaneous>());
    relays.push_back(std::make_unique<Thermal>());
    for (double a : {120.0, 250.0, 260.0, 450.0})
        for (auto& r : relays) r->check(a);
}
