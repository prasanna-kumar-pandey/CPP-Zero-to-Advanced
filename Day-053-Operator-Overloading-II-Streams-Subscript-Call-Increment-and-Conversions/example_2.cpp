// Day 053 · Operator Overloading II: Streams, Subscript, Call, Increment and Conversions
// operator[], operator() and explicit operator bool
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <cmath>
#include <iostream>
#include <map>
#include <string>

class Polynomial {                              // operator() evaluates, operator[] gives coefficients
public:
    explicit Polynomial(std::map<int, double> c) : c_(std::move(c)) {}
    double operator()(double x) const { double s = 0; for (auto [p, k] : c_) s += k * std::pow(x, p); return s; }
    double operator[](int power) const { auto it = c_.find(power); return it == c_.end() ? 0 : it->second; }
private:
    std::map<int, double> c_;
};

class Breaker {
public:
    void close() { closed_ = true; }
    void trip() { closed_ = false; }
    explicit operator bool() const { return closed_; }    // explicit: works in if, but not as an int
private:
    bool closed_ = false;
};

int main() {
    Polynomial losses({{0, 1.2}, {2, 0.015}});            // P_loss = 1.2 + 0.015 I^2 (kW)
    for (double i : {10.0, 20.0, 40.0}) std::cout << "loss at " << i << " A = " << losses(i) << " kW\n";
    std::cout << "coefficient of I^2: " << losses[2] << ", of I^1: " << losses[1] << '\n';
    Breaker cb;
    cb.close();
    if (cb) std::cout << "breaker closed\n";
    cb.trip();
    std::cout << "after trip: " << (cb ? "closed" : "open") << '\n';
    // int n = cb;   error: explicit conversion prevents accidental use as a number
}
