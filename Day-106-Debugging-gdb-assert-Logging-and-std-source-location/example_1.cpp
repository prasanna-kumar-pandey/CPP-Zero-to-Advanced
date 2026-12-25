// Day 106 · Debugging: gdb, assert, Logging and std::source_location
// assert and a debug-only invariant check
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <cassert>
#include <iostream>
#include <vector>

class Battery {
public:
    explicit Battery(double capacityKwh) : cap_(capacityKwh) { assert(capacityKwh > 0 && "capacity must be positive"); }
    void charge(double kwh) {
        assert(kwh >= 0);
        soc_ = std::min(cap_, soc_ + kwh);
        checkInvariant();
    }
    double discharge(double kwh) {
        double given = std::min(kwh, soc_);
        soc_ -= given;
        checkInvariant();
        return given;
    }
    double soc() const { return soc_; }
private:
    void checkInvariant() const { assert(soc_ >= 0 && soc_ <= cap_); }   // removed entirely with -DNDEBUG
    double cap_, soc_ = 0;
};

int main() {
    Battery b(10);
    b.charge(7.5);
    std::cout << "gave " << b.discharge(3) << " kWh, soc " << b.soc() << '\n';
    std::cout << "gave " << b.discharge(9) << " kWh (asked 9), soc " << b.soc() << '\n';
    // b.charge(-1);   would stop the program: Assertion `kwh >= 0' failed, with file and line
    std::cout << "all assertions held\n";
}
