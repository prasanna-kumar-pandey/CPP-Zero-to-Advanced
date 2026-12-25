// Day 057 · Virtual Functions and Runtime Polymorphism
// Polymorphic loads: one loop, many behaviours
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <cmath>
#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Load {
public:
    Load(std::string name, double kw) : name_(std::move(name)), kw_(kw) {}
    virtual ~Load() = default;
    virtual double powerAt(double hour) const { (void)hour; return kw_; }
    virtual std::string kind() const { return "constant"; }
    const std::string& name() const { return name_; }
protected:
    std::string name_;
    double kw_;
};

class Lighting : public Load {
public:
    using Load::Load;
    double powerAt(double h) const override { return h >= 18 || h < 6 ? kw_ : 0.1 * kw_; }
    std::string kind() const override { return "lighting"; }
};

class MotorLoad : public Load {
public:
    using Load::Load;
    double powerAt(double h) const override { return h >= 9 && h < 17 ? kw_ / 0.88 : 0; }
    std::string kind() const override { return "motor"; }
};

class Rooftop final : public Load {
public:
    using Load::Load;
    double powerAt(double h) const override { return h >= 7 && h <= 17 ? -kw_ * std::sin(3.14159265 * (h - 7) / 10) : 0; }
    std::string kind() const override { return "solar"; }
};

int main() {
    std::vector<std::unique_ptr<Load>> loads;
    loads.push_back(std::make_unique<Load>("Server room", 4));
    loads.push_back(std::make_unique<Lighting>("Street lights", 6));
    loads.push_back(std::make_unique<MotorLoad>("Workshop", 7.5));
    loads.push_back(std::make_unique<Rooftop>("Rooftop PV", 10));
    for (int hour : {3, 12, 20}) {
        double net = 0;
        std::cout << std::format("{:02}:00 ", hour);
        for (const auto& l : loads) { double p = l->powerAt(hour); net += p; std::cout << std::format("{}({})={:.1f} ", l->name(), l->kind(), p); }
        std::cout << std::format("| net {:.2f} kW\n", net);
    }
}
