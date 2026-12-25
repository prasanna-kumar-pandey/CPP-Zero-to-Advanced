// Day 079 · Ranges and Views (C++20)
// Range algorithms with projections
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Feeder { std::string name; double mw; int outages; };

int main() {
    std::vector<Feeder> f{{"North", 4.2, 3}, {"South", 3.7, 0}, {"East", 5.1, 7}, {"West", 2.9, 1}};
    std::ranges::sort(f, std::ranges::greater{}, &Feeder::mw);            // sort by load, descending
    for (const auto& x : f) std::cout << x.name << ' ' << x.mw << "  ";
    auto worst = std::ranges::max_element(f, {}, &Feeder::outages);
    std::cout << "\nmost outages: " << worst->name << '\n';
    auto it = std::ranges::find(f, "West", &Feeder::name);
    std::cout << "West carries " << it->mw << " MW\n";
    std::cout << "feeders with outages: " << std::ranges::count_if(f, [](int o) { return o > 0; }, &Feeder::outages) << '\n';
}
