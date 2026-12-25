// Day 067 · Concepts and requires (C++20)
// A custom concept with requires-expressions for "meter-like" types
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <concepts>
#include <iostream>
#include <string>
#include <vector>

template <typename T>
concept MeterLike = requires(const T& m) {
    { m.id() } -> std::convertible_to<std::string>;
    { m.kwh() } -> std::convertible_to<double>;
};

struct SmartMeter { std::string id() const { return "SM-1"; } double kwh() const { return 412.5; } };
struct OldMeter { std::string id() const { return "OLD-9"; } int kwh() const { return 98; } };
struct NotAMeter { double value() const { return 1; } };

template <MeterLike M>
double totalEnergy(const std::vector<M>& meters) {
    double s = 0;
    for (const auto& m : meters) s += m.kwh();
    return s;
}

template <MeterLike M>
void print(const M& m) { std::cout << m.id() << ": " << m.kwh() << " kWh\n"; }

int main() {
    print(SmartMeter{});
    print(OldMeter{});
    std::cout << "total " << totalEnergy(std::vector<SmartMeter>(3)) << '\n';
    static_assert(MeterLike<SmartMeter> && MeterLike<OldMeter> && !MeterLike<NotAMeter>);
    std::cout << "NotAMeter satisfies MeterLike? " << std::boolalpha << MeterLike<NotAMeter> << '\n';
}
