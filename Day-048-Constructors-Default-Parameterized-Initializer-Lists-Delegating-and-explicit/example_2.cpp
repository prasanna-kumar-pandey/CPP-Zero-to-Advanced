// Day 048 · Constructors: Default, Parameterized, Initializer Lists, Delegating and explicit
// const members, references and initialization order
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <string>

class Meter {
public:
    Meter(std::string id, const std::string& site, double multiplier)
        : id_(std::move(id)), site_(site), multiplier_(multiplier), label_(id_ + "@" + site_) {}   // order = declaration order
    double energy(double raw) const { return raw * multiplier_; }
    const std::string& label() const { return label_; }
private:
    const std::string id_;            // const member: must be set in the initializer list
    const std::string& site_;         // reference member: must be bound in the initializer list
    const double multiplier_;
    std::string label_;               // declared last, so id_ and site_ are ready when it is built
};

int main() {
    std::string site = "Substation-3";
    Meter m("EM-77", site, 40.0);     // CT ratio multiplier
    std::cout << m.label() << " reads " << m.energy(12.5) << " kWh\n";
}
