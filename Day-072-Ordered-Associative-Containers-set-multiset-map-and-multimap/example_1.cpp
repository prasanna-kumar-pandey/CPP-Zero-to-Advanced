// Day 072 · Ordered Associative Containers: set, multiset, map and multimap
// map: word counts, safe lookups and ordered iteration
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <map>
#include <sstream>
#include <string>

int main() {
    std::string text = "the grid supplies power and the micro grid supplies power when the main grid fails";
    std::map<std::string, int> freq;
    std::istringstream in(text);
    for (std::string w; in >> w;) ++freq[w];                      // operator[] creates missing keys with 0
    for (const auto& [word, n] : freq) std::cout << word << '=' << n << ' ';
    std::cout << '\n';
    if (auto it = freq.find("solar"); it == freq.end()) std::cout << "solar not found (find does not insert)\n";
    std::cout << std::boolalpha << "contains grid: " << freq.contains("grid") << ", at(\"the\") = " << freq.at("the") << '\n';
    auto [it, inserted] = freq.try_emplace("battery", 1);
    std::cout << "try_emplace battery: inserted " << inserted << ", value " << it->second << '\n';
    freq.insert_or_assign("power", 99);
    std::cout << "power now " << freq["power"] << ", size " << freq.size() << '\n';
}
