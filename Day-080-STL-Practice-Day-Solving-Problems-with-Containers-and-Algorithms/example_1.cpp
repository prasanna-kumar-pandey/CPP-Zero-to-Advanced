// Day 080 · STL Practice Day: Solving Problems with Containers and Algorithms
// Two-sum, group anagrams and top-K frequent words
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <algorithm>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
    std::vector<int> prices{120, 450, 300, 75, 980, 525};
    std::unordered_map<int, std::size_t> seen;
    for (std::size_t i = 0; i < prices.size(); ++i) {
        if (auto it = seen.find(600 - prices[i]); it != seen.end()) { std::cout << "two items costing 600: indexes " << it->second << " and " << i << '\n'; break; }
        seen[prices[i]] = i;
    }
    std::map<std::string, std::vector<std::string>> groups;
    for (std::string w : {"listen", "silent", "enlist", "google", "gogole", "cat", "act", "dog"}) {
        std::string key = w;
        std::sort(key.begin(), key.end());
        groups[key].push_back(w);
    }
    for (const auto& [k, g] : groups) { for (const auto& w : g) std::cout << w << ' '; std::cout << "| "; }
    std::cout << '\n';
    std::istringstream text("java c++ python c++ java c++ rust go python c++ java");
    std::unordered_map<std::string, int> freq;
    for (std::string w; text >> w;) ++freq[w];
    std::vector<std::pair<std::string, int>> items(freq.begin(), freq.end());
    std::partial_sort(items.begin(), items.begin() + 3, items.end(), [](const auto& a, const auto& b) { return a.second != b.second ? a.second > b.second : a.first < b.first; });
    for (int i = 0; i < 3; ++i) std::cout << items[static_cast<std::size_t>(i)].first << '=' << items[static_cast<std::size_t>(i)].second << ' ';
    std::cout << '\n';
}
