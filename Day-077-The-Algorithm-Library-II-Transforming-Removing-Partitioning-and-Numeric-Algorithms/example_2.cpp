// Day 077 · The Algorithm Library II: Transforming, Removing, Partitioning and Numeric Algorithms
// unique, reverse, rotate, partition and set operations
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>

void print(const char* label, const std::vector<int>& v) { std::cout << label << ':'; for (int x : v) std::cout << ' ' << x; std::cout << '\n'; }

int main() {
    std::vector<int> v{5, 1, 3, 3, 9, 1, 5, 5, 7};
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
    print("sorted unique", v);
    std::reverse(v.begin(), v.end());
    print("reversed", v);
    std::rotate(v.begin(), v.begin() + 2, v.end());
    print("rotated left by 2", v);
    auto mid = std::stable_partition(v.begin(), v.end(), [](int x) { return x % 3 == 0; });
    std::cout << "multiples of 3 first (" << mid - v.begin() << " of them):";
    for (int x : v) std::cout << ' ' << x;
    std::cout << '\n';
    std::vector<int> ee{1, 3, 5, 7, 9}, cs{3, 4, 5, 6}, both, either, onlyEe;
    std::set_intersection(ee.begin(), ee.end(), cs.begin(), cs.end(), std::back_inserter(both));
    std::set_union(ee.begin(), ee.end(), cs.begin(), cs.end(), std::back_inserter(either));
    std::set_difference(ee.begin(), ee.end(), cs.begin(), cs.end(), std::back_inserter(onlyEe));
    print("intersection", both);
    print("union", either);
    print("difference", onlyEe);
}
