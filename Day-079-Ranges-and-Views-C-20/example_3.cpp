// Day 079 · Ranges and Views (C++20)
// Views over maps and strings: keys, values, split and take_while
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <map>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

int main() {
    std::map<std::string, double> stock{{"MCB", 40}, {"RCCB", 12}, {"Fuse", 150}, {"Isolator", 6}};
    std::cout << "items:";
    for (const auto& k : stock | std::views::keys) std::cout << ' ' << k;
    double total = 0;
    for (double q : stock | std::views::values) total += q;
    std::cout << "\ntotal quantity " << total << '\n';
    std::string_view csv = "EM-104,Sector 7,231.4,12.8,OK";
    for (auto part : csv | std::views::split(',')) std::cout << '[' << std::string_view(part.begin(), part.end()) << "] ";
    std::cout << "\nreadings until the first fault:";
    std::vector<int> v{230, 231, 229, 0, 232, 233};
    for (int x : v | std::views::take_while([](int a) { return a > 0; })) std::cout << ' ' << x;
    std::cout << '\n';
}
