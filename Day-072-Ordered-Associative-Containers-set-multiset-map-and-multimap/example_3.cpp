// Day 072 · Ordered Associative Containers: set, multiset, map and multimap
// multimap, custom comparators and range queries on a time series
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <algorithm>
#include <cctype>
#include <iostream>
#include <map>
#include <string>

struct CaseInsensitive {
    bool operator()(const std::string& a, const std::string& b) const {
        return std::lexicographical_compare(a.begin(), a.end(), b.begin(), b.end(), [](char x, char y) { return std::tolower(static_cast<unsigned char>(x)) < std::tolower(static_cast<unsigned char>(y)); });
    }
};

int main() {
    std::multimap<std::string, std::string> phoneBook{{"Asha", "98xxxx0001"}, {"Bilal", "97xxxx0002"}, {"Asha", "99xxxx0003"}};
    auto [b, e] = phoneBook.equal_range("Asha");
    std::cout << "Asha's numbers:";
    for (auto it = b; it != e; ++it) std::cout << ' ' << it->second;
    std::cout << '\n';

    std::map<std::string, int, CaseInsensitive> stock{{"MCB", 40}, {"fuse", 15}};
    std::cout << "lookup 'mcb' with a case-insensitive map: " << stock.at("mcb") << '\n';

    std::map<std::string, double> load{{"08:00", 42}, {"10:00", 55.5}, {"12:00", 61.2}, {"14:00", 58}, {"18:00", 71.4}, {"22:00", 39.9}};
    std::cout << "between 10:00 and 14:00:";
    for (auto it = load.lower_bound("10:00"); it != load.upper_bound("14:00"); ++it) std::cout << ' ' << it->first << '=' << it->second;
    std::cout << "\nfirst " << load.begin()->first << ", last " << load.rbegin()->first << '\n';
}
