// Day 076 · The Algorithm Library I: Searching, Counting, Sorting and Binary Search
// Binary search: lower_bound, upper_bound and equal_range
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> slabsFrom{0, 101, 301, 501};                  // tariff slab starting units
    std::vector<double> rates{3.0, 5.5, 7.8, 9.2};
    for (int units : {50, 101, 400, 900}) {
        auto it = std::upper_bound(slabsFrom.begin(), slabsFrom.end(), units) - 1;    // last slab start <= units
        std::cout << units << " units fall in the slab starting at " << *it << " (rate " << rates[static_cast<std::size_t>(it - slabsFrom.begin())] << ")\n";
    }
    std::vector<int> v{1, 3, 3, 3, 5, 8, 13};
    auto lo = std::lower_bound(v.begin(), v.end(), 3), hi = std::upper_bound(v.begin(), v.end(), 3);
    std::cout << "3 appears " << hi - lo << " times, first at index " << lo - v.begin() << '\n';
    std::cout << std::boolalpha << "binary_search 8: " << std::binary_search(v.begin(), v.end(), 8) << ", 9: " << std::binary_search(v.begin(), v.end(), 9) << '\n';
    auto [a, b] = std::equal_range(v.begin(), v.end(), 4);
    std::cout << "insertion point for 4: index " << a - v.begin() << " (empty range: " << (a == b) << ")\n";
}
