// Day 051 · static Members, Friends and Singletons
// friend functions and friend classes
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <cmath>
#include <iostream>

class Phasor {
public:
    Phasor(double re, double im) : re_(re), im_(im) {}
    friend double magnitude(const Phasor& p);                 // friend function
    friend class PhasorPrinter;                               // friend class
private:
    double re_, im_;
};

double magnitude(const Phasor& p) { return std::hypot(p.re_, p.im_); }

class PhasorPrinter {
public:
    static void print(const Phasor& p) {
        std::cout << p.re_ << (p.im_ < 0 ? " - j" : " + j") << std::abs(p.im_) << "  |" << magnitude(p) << "|\n";
    }
};

int main() {
    Phasor v(230, 0), z(8, -6);
    PhasorPrinter::print(v);
    PhasorPrinter::print(z);
}
