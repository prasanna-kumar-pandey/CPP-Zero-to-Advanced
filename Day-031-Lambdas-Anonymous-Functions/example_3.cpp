// Day 031 · Lambdas: Anonymous Functions
// Functions that return lambdas (closures)
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <functional>
#include <iostream>
#include <vector>

std::function<double(double)> makeTariff(double perUnit, double fixedCharge) {
    return [=](double units) { return fixedCharge + units * perUnit; };    // copies the parameters
}

auto makeThreshold(double limit) {
    return [limit](double v) { return v > limit; };
}

int main() {
    auto domestic = makeTariff(4.5, 100), commercial = makeTariff(7.8, 250);
    for (double u : {50.0, 200.0, 500.0}) std::cout << u << " units: domestic " << domestic(u) << ", commercial " << commercial(u) << '\n';
    auto overVoltage = makeThreshold(253);
    std::vector<double> v{229, 255, 241, 260};
    int count = 0;
    for (double x : v) count += overVoltage(x);
    std::cout << count << " readings above 253 V\n";
    auto compose = [](auto f, auto g) { return [=](auto x) { return f(g(x)); }; };
    auto plusTaxAfterDiscount = compose([](double x) { return x * 1.18; }, [](double x) { return x - 100; });
    std::cout << "(1000 - 100) * 1.18 = " << plusTaxAfterDiscount(1000.0) << '\n';
}
