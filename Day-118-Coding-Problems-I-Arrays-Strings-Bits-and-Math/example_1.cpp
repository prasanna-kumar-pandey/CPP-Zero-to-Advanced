// Day 118 · Coding Problems I: Arrays, Strings, Bits and Math
// Kadane, rotate by reversal, Dutch flag and majority element
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <algorithm>
#include <iostream>
#include <vector>

void print(const char* l, const std::vector<int>& v) { std::cout << l << ':'; for (int x : v) std::cout << ' ' << x; std::cout << '\n'; }

int main() {
    std::vector<int> profit{-2, 1, -3, 4, -1, 2, 1, -5, 4};
    int best = profit[0], cur = 0;
    std::size_t s = 0, bs = 0, be = 0;
    for (std::size_t i = 0; i < profit.size(); ++i) {
        if (cur <= 0) { cur = profit[i]; s = i; } else cur += profit[i];
        if (cur > best) { best = cur; bs = s; be = i; }
    }
    std::cout << "maximum subarray sum " << best << " from index " << bs << " to " << be << '\n';
    std::vector<int> v{1, 2, 3, 4, 5, 6, 7};
    std::size_t k = 3;
    std::reverse(v.begin(), v.end());
    std::reverse(v.begin(), v.begin() + static_cast<long>(k));
    std::reverse(v.begin() + static_cast<long>(k), v.end());
    print("rotated right by 3", v);
    std::vector<int> flags{2, 0, 1, 2, 1, 0, 0, 2, 1};
    std::size_t lo = 0, mid = 0, hi = flags.size();
    while (mid < hi) {
        if (flags[mid] == 0) std::swap(flags[lo++], flags[mid++]);
        else if (flags[mid] == 1) ++mid;
        else std::swap(flags[mid], flags[--hi]);
    }
    print("dutch flag", flags);
    std::vector<int> votes{3, 1, 3, 3, 2, 3, 3, 1};
    int cand = 0, count = 0;
    for (int x : votes) { if (count == 0) cand = x; count += x == cand ? 1 : -1; }
    std::cout << "majority element " << cand << '\n';
}
