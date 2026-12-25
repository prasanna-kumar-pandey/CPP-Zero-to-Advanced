// Day 036 · Classic Array Algorithms: Searching, Sorting and Problems
// Rotation, majority vote and the Dutch national flag
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <algorithm>
#include <iostream>
#include <vector>

void print(const std::vector<int>& v) { for (int x : v) std::cout << x << ' '; std::cout << '\n'; }

int main() {
    std::vector<int> r{1, 2, 3, 4, 5, 6, 7};
    std::size_t k = 3;
    std::reverse(r.begin(), r.end());
    std::reverse(r.begin(), r.begin() + static_cast<long>(k));
    std::reverse(r.begin() + static_cast<long>(k), r.end());
    std::cout << "rotated right by 3: "; print(r);

    std::vector<int> votes{2, 2, 1, 1, 2, 2, 3, 2};
    int cand = 0, count = 0;
    for (int v : votes) { if (count == 0) cand = v; count += v == cand ? 1 : -1; }
    std::cout << "majority candidate: " << cand << '\n';

    std::vector<int> f{2, 0, 1, 2, 1, 0, 0, 2, 1};
    std::size_t lo = 0, mid = 0, hi = f.size() - 1;
    while (mid <= hi && hi < f.size()) {
        if (f[mid] == 0) std::swap(f[lo++], f[mid++]);
        else if (f[mid] == 1) ++mid;
        else { std::swap(f[mid], f[hi]); if (hi == 0) break; --hi; }
    }
    std::cout << "0s, 1s, 2s in one pass: "; print(f);
}
