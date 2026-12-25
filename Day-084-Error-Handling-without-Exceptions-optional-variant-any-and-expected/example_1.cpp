// Day 084 · Error Handling without Exceptions: optional, variant, any and expected
// std::optional for values that may be missing
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <map>
#include <optional>
#include <string>

std::optional<double> findTariff(const std::map<std::string, double>& t, const std::string& category) {
    if (auto it = t.find(category); it != t.end()) return it->second;
    return std::nullopt;
}

std::optional<int> parsePositive(const std::string& s) {
    if (s.empty() || s.find_first_not_of("0123456789") != std::string::npos) return {};
    return std::stoi(s);
}

int main() {
    std::map<std::string, double> tariff{{"domestic", 4.5}, {"commercial", 7.8}};
    for (std::string c : {"domestic", "railway"}) {
        auto rate = findTariff(tariff, c);
        if (rate) std::cout << c << ": Rs " << *rate << " per unit\n";
        else std::cout << c << ": no tariff, using default " << rate.value_or(6.0) << '\n';
    }
    for (std::string s : {"250", "-4", "12a", ""})
        std::cout << '"' << s << "\" -> " << (parsePositive(s) ? std::to_string(*parsePositive(s)) : std::string("invalid")) << '\n';
}
