// Day 047 · Classes and Objects: struct vs class, Members and Access
// struct for plain data, class for invariants
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct Reading {                    // plain data: public members, no invariants
    std::string meter;
    double kwh;
};

class Battery {                     // invariant: 0 <= charge <= capacity
public:
    explicit Battery(double capacityKwh) : capacity_(capacityKwh) {
        if (capacityKwh <= 0) throw std::invalid_argument("capacity must be positive");
    }
    double charge(double kwh) { double accepted = std::min(kwh, capacity_ - stored_); stored_ += accepted; return accepted; }
    double discharge(double kwh) { double given = std::min(kwh, stored_); stored_ -= given; return given; }
    double soc() const { return 100 * stored_ / capacity_; }
private:
    double capacity_;
    double stored_ = 0;
};

int main() {
    std::vector<Reading> rs{{"EM-1", 12.5}, {"EM-2", 9.75}};
    for (const auto& r : rs) std::cout << r.meter << ' ' << r.kwh << '\n';
    Battery b(10);
    std::cout << "accepted " << b.charge(14) << " kWh, SoC " << b.soc() << "%\n";
    std::cout << "gave " << b.discharge(3.5) << " kWh, SoC " << b.soc() << "%\n";
    try { Battery bad(-1); } catch (const std::invalid_argument& e) { std::cout << "error: " << e.what() << '\n'; }
}
