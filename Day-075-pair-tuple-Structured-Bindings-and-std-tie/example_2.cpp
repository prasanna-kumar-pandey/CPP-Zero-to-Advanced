// Day 075 · pair, tuple, Structured Bindings and std::tie
// Structured bindings with tuples, structs, arrays and maps
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <array>
#include <iostream>
#include <map>
#include <string>
#include <tuple>

struct Reading { std::string meter; double kwh; bool estimated; };

std::tuple<bool, std::string> validate(double v) { return v < 207 || v > 253 ? std::tuple{false, "out of range"} : std::tuple{true, "ok"}; }

int main() {
    auto [ok, why] = validate(262);
    std::cout << "valid: " << std::boolalpha << ok << " (" << why << ")\n";
    Reading r{"EM-9", 98.5, true};
    auto& [meter, kwh, est] = r;                    // references into r
    kwh += 1.5;
    std::cout << meter << ' ' << r.kwh << " estimated " << est << '\n';
    std::array<int, 3> rgb{255, 128, 0};
    auto [red, green, blue] = rgb;
    std::cout << "rgb " << red << ',' << green << ',' << blue << '\n';
    std::map<std::string, int> stock{{"MCB", 40}, {"RCCB", 12}};
    for (const auto& [item, qty] : stock) std::cout << item << ':' << qty << ' ';
    if (auto [it, inserted] = stock.insert({"MCB", 99}); !inserted) std::cout << "\nMCB already present with " << it->second << '\n';
}
