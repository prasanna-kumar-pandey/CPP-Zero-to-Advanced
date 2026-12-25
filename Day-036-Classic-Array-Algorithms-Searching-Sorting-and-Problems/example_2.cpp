// Day 036 · Classic Array Algorithms: Searching, Sorting and Problems
// Kadane, prefix sums and two pointers
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <vector>

int main() {
    std::vector<int> profit{-2, 1, -3, 4, -1, 2, 1, -5, 4};
    int best = profit[0], cur = profit[0];
    std::size_t start = 0, bl = 0, br = 0;
    for (std::size_t i = 1; i < profit.size(); ++i) {
        if (cur + profit[i] < profit[i]) { cur = profit[i]; start = i; } else cur += profit[i];
        if (cur > best) { best = cur; bl = start; br = i; }
    }
    std::cout << "max subarray sum " << best << " from " << bl << " to " << br << '\n';

    std::vector<int> kwh{5, 3, 8, 6, 2, 7, 4, 9}, pre(kwh.size() + 1, 0);
    for (std::size_t i = 0; i < kwh.size(); ++i) pre[i + 1] = pre[i] + kwh[i];
    std::cout << "energy in hours 2..5 = " << pre[6] - pre[2] << " (O(1) per query)\n";

    std::vector<int> sorted{1, 3, 4, 6, 8, 11, 15};
    int target = 14;
    std::size_t i = 0, j = sorted.size() - 1;
    while (i < j) {
        int s = sorted[i] + sorted[j];
        if (s == target) { std::cout << "pair with sum " << target << ": " << sorted[i] << " + " << sorted[j] << '\n'; break; }
        if (s < target) ++i; else --j;
    }
}
