// Day 058 · Abstract Classes, Interfaces and Object Slicing
// An abstract base with pure virtual functions
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class PowerPlant {
public:
    PowerPlant(std::string name, double mw) : name_(std::move(name)), mw_(mw) {}
    virtual ~PowerPlant() = default;
    virtual double capacityFactor() const = 0;          // pure virtual
    virtual double co2PerMwh() const = 0;
    double annualMwh() const { return mw_ * capacityFactor() * 8760; }    // shared code
    std::string summary() const {
        return std::format("{:<16} {:5.0f} MW  CF {:3.0f}%  {:>9.0f} MWh/yr  CO2 {:>9.0f} t", name_, mw_, 100 * capacityFactor(), annualMwh(), annualMwh() * co2PerMwh());
    }
protected:
    std::string name_;
    double mw_;
};

class Coal : public PowerPlant { public: using PowerPlant::PowerPlant; double capacityFactor() const override { return 0.62; } double co2PerMwh() const override { return 0.95; } };
class Solar : public PowerPlant { public: using PowerPlant::PowerPlant; double capacityFactor() const override { return 0.21; } double co2PerMwh() const override { return 0; } };
class Hydro : public PowerPlant {
public:
    Hydro(std::string n, double mw, bool goodMonsoon) : PowerPlant(std::move(n), mw), monsoon_(goodMonsoon) {}
    double capacityFactor() const override { return monsoon_ ? 0.48 : 0.36; }
    double co2PerMwh() const override { return 0.01; }
private:
    bool monsoon_;
};

int main() {
    std::vector<std::unique_ptr<PowerPlant>> fleet;
    fleet.push_back(std::make_unique<Coal>("Thermal Unit 5", 500));
    fleet.push_back(std::make_unique<Solar>("Desert Solar", 300));
    fleet.push_back(std::make_unique<Hydro>("Valley Hydro", 240, true));
    for (const auto& p : fleet) std::cout << p->summary() << '\n';
    // PowerPlant p("x", 1);   error: cannot declare an object of abstract type
}
