// Day 115 · Greedy Algorithms, Two Pointers, Sliding Windows and Binary Search on the Answer
// Binary search on the answer: minimum cable rating and integer square root
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

bool canSplit(const std::vector<int>& loads, int feeders, int maxPerFeeder) {   // contiguous loads, each feeder <= limit
    int used = 1, cur = 0;
    for (int l : loads) {
        if (l > maxPerFeeder) return false;
        if (cur + l > maxPerFeeder) { ++used; cur = 0; }
        cur += l;
    }
    return used <= feeders;
}

long long isqrt(long long n) {
    long long lo = 0, hi = std::min(n, 3'037'000'499LL);
    while (lo < hi) { long long mid = (lo + hi + 1) / 2; if (mid * mid <= n) lo = mid; else hi = mid - 1; }
    return lo;
}

int main() {
    std::vector<int> streetLoads{30, 45, 20, 60, 25, 40, 35, 50};      // kW along a street, in order
    for (int feeders : {2, 3, 4}) {
        int lo = *std::max_element(streetLoads.begin(), streetLoads.end()), hi = std::accumulate(streetLoads.begin(), streetLoads.end(), 0);
        while (lo < hi) { int mid = (lo + hi) / 2; if (canSplit(streetLoads, feeders, mid)) hi = mid; else lo = mid + 1; }
        std::cout << feeders << " feeders: each must carry at most " << lo << " kW\n";
    }
    std::cout << "isqrt(10^12 + 7) = " << isqrt(1'000'000'000'007LL) << ", isqrt(99) = " << isqrt(99) << '\n';
}
