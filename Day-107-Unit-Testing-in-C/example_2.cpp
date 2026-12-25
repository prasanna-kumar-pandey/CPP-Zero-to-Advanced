// Day 107 · Unit Testing in C++
// Making code testable: injecting a clock and a random source
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <functional>
#include <iostream>
#include <random>
#include <string>

class StreetLight {
public:
    using Clock = std::function<int()>;                        // returns the hour 0..23
    explicit StreetLight(Clock clock) : clock_(std::move(clock)) {}
    bool shouldBeOn() const { int h = clock_(); return h >= 18 || h < 6; }
private:
    Clock clock_;
};

int rollFaultCode(std::mt19937& gen) { return std::uniform_int_distribution<int>(100, 199)(gen); }

int main() {
    int failures = 0;
    auto expect = [&](bool ok, const std::string& what) { std::cout << (ok ? "PASS " : "FAIL ") << what << '\n'; failures += !ok; };
    for (int h : {5, 6, 12, 17, 18, 23}) {
        StreetLight light([h] { return h; });                   // a fake clock: the test controls time
        expect(light.shouldBeOn() == (h >= 18 || h < 6), "hour " + std::to_string(h));
    }
    std::mt19937 a(123), b(123);                                // same seed: reproducible "random" behaviour
    expect(rollFaultCode(a) == rollFaultCode(b), "seeded generator gives repeatable results");
    std::cout << failures << " failures\n";
}
