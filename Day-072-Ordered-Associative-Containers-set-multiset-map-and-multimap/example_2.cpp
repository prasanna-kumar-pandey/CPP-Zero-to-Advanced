// Day 072 · Ordered Associative Containers: set, multiset, map and multimap
// set and multiset with lower_bound: picking standard ratings
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <functional>
#include <iostream>
#include <set>

int main() {
    std::set<int> mcb{6, 10, 16, 20, 25, 32, 40, 50, 63};
    for (int load : {7, 18, 32, 45, 70}) {
        auto it = mcb.lower_bound(load);                   // smallest rating >= load
        std::cout << "load " << load << " A -> MCB " << (it == mcb.end() ? std::string("none, use an MCCB") : std::to_string(*it) + " A") << '\n';
    }
    std::multiset<double, std::greater<>> scores{8.9, 9.2, 9.4, 8.9, 7.8, 9.2};   // descending, duplicates allowed
    std::cout << "scores:";
    for (double s : scores) std::cout << ' ' << s;
    std::cout << "\ncount of 8.9: " << scores.count(8.9) << '\n';
    auto [lo, hi] = mcb.equal_range(25);
    std::cout << "equal_range(25) contains " << std::distance(lo, hi) << " element\n";
}
