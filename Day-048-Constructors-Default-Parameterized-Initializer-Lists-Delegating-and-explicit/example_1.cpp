// Day 048 · Constructors: Default, Parameterized, Initializer Lists, Delegating and explicit
// Constructor overloading, initializer lists and delegation
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <format>
#include <iostream>
#include <string>

class Motor {
public:
    Motor() = default;
    Motor(std::string model, double kw, int poles, double hz) : model_(std::move(model)), kw_(kw), poles_(poles), hz_(hz) {
        std::cout << "  main constructor: " << model_ << '\n';
    }
    Motor(std::string model, double kw) : Motor(std::move(model), kw, 4, 50) {}   // delegating
    explicit Motor(double kw) : Motor("generic", kw) {}

    double syncRpm() const { return 120 * hz_ / poles_; }
    std::string describe() const { return std::format("{} {:.1f} kW {}-pole {:.0f} Hz -> {:.0f} rpm", model_, kw_, poles_, hz_, syncRpm()); }

private:
    std::string model_ = "unknown";
    double kw_ = 0;
    int poles_ = 4;
    double hz_ = 50;
};

int main() {
    Motor a("IM-A", 7.5, 2, 50), b("IM-B", 11), c(3.7), d;
    for (const Motor& m : {a, b, c, d}) std::cout << m.describe() << '\n';
    // Motor e = 5.5;   error: the constructor is explicit, no implicit double -> Motor
}
