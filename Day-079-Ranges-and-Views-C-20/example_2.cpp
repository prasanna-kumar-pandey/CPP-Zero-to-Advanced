// Day 079 · Ranges and Views (C++20)
// View pipelines: filter, transform, take and iota
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <ranges>
#include <vector>

int main() {
    std::vector<double> readings{229.5, -1, 255.1, 231.0, 0, 262.4, 230.2, 241.7, 228.3};
    auto valid = [](double v) { return v > 100; };
    auto deviation = [](double v) { return v - 230.0; };
    for (double d : readings | std::views::filter(valid) | std::views::transform(deviation) | std::views::take(4))
        std::cout << d << ' ';
    std::cout << "\nsquares of odd numbers below 20:";
    for (int x : std::views::iota(1, 20) | std::views::filter([](int n) { return n % 2; }) | std::views::transform([](int n) { return n * n; }))
        std::cout << ' ' << x;
    std::cout << "\nreversed, skipping the first two:";
    for (double v : readings | std::views::reverse | std::views::drop(2)) std::cout << ' ' << v;
    auto r = readings | std::views::filter(valid);
    std::vector<double> stored(r.begin(), r.end());          // materialise a view into a container
    std::cout << "\nstored " << stored.size() << " valid readings\n";
}
