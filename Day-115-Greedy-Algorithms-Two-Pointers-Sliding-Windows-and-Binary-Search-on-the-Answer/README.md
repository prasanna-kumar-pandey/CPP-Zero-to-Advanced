# Day 115 · Greedy Algorithms, Two Pointers, Sliding Windows and Binary Search on the Answer

_Data Structures and Algorithms in C++_

## Greedy
Take the locally best choice at each step — correct only when the problem has the greedy-choice property (prove it or find a counter-example). Examples: activity selection (earliest finish), fractional knapsack, Huffman coding, interval scheduling, Kruskal/Prim/Dijkstra.

## Two pointers and sliding windows
Process a sorted array or a sequence with two indexes moving in one pass: pair sums, removing duplicates, longest substring without repeats, subarray sums.

## Binary search on the answer
If "can we do it with value X?" is monotonic (false…false true…true), binary-search X: minimum capacity to ship packages in D days, minimum maximum load per feeder, square roots, etc.

## Examples

### Example 1: Greedy: activity selection and fractional knapsack  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Booking { std::string who; int start, end; };
struct Fuel { std::string name; double kg, energyMJ; };

int main() {
    std::vector<Booking> lab{{"Asha", 9, 11}, {"Bilal", 10, 12}, {"Chirag", 11, 13}, {"Disha", 12, 14}, {"Esha", 13, 15}, {"Farhan", 8, 9}, {"Gita", 14, 17}};
    std::sort(lab.begin(), lab.end(), [](const Booking& a, const Booking& b) { return a.end < b.end; });   // earliest finish first
    int freeAt = 0;
    std::cout << "lab slots granted:";
    for (const auto& b : lab) if (b.start >= freeAt) { std::cout << ' ' << b.who << '(' << b.start << '-' << b.end << ')'; freeAt = b.end; }
    std::vector<Fuel> fuels{{"coal", 50, 1200}, {"biomass", 40, 600}, {"diesel", 20, 900}, {"lpg", 10, 500}};
    std::sort(fuels.begin(), fuels.end(), [](const Fuel& a, const Fuel& b) { return a.energyMJ / a.kg > b.energyMJ / b.kg; });   // best energy per kg first
    double capacity = 60, energy = 0;
    std::cout << "\ntruck (60 kg):";
    for (const auto& f : fuels) {
        double take = std::min(capacity, f.kg);
        if (take <= 0) break;
        energy += take * f.energyMJ / f.kg;
        capacity -= take;
        std::cout << ' ' << take << " kg " << f.name;
    }
    std::cout << " -> " << energy << " MJ\n";
}
```

### Example 2: Two pointers and sliding window problems  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
    std::vector<int> sorted{1, 3, 4, 6, 8, 11, 14};
    for (std::size_t i = 0, j = sorted.size() - 1; i < j;) {
        int s = sorted[i] + sorted[j];
        if (s == 15) { std::cout << "pair summing to 15: " << sorted[i] << " + " << sorted[j] << '\n'; break; }
        s < 15 ? ++i : --j;
    }
    std::string s = "abcabcbbmicrogrid";
    std::unordered_map<char, std::size_t> last;
    std::size_t best = 0, start = 0, bestStart = 0;
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (auto it = last.find(s[i]); it != last.end() && it->second >= start) start = it->second + 1;
        last[s[i]] = i;
        if (i - start + 1 > best) { best = i - start + 1; bestStart = start; }
    }
    std::cout << "longest substring without repeats: \"" << s.substr(bestStart, best) << "\" (" << best << ")\n";
    std::vector<int> kw{2, 1, 5, 1, 3, 2, 7, 1, 4};
    int window = 3, sum = 0, maxSum = 0;
    std::size_t at = 0;
    for (std::size_t i = 0; i < kw.size(); ++i) {
        sum += kw[i];
        if (i >= static_cast<std::size_t>(window)) sum -= kw[i - static_cast<std::size_t>(window)];
        if (i + 1 >= static_cast<std::size_t>(window) && sum > maxSum) { maxSum = sum; at = i + 1 - static_cast<std::size_t>(window); }
    }
    std::cout << "busiest 3 hours start at hour " << at << " with " << maxSum << " kWh\n";
}
```

### Example 3: Binary search on the answer: minimum cable rating and integer square root  ([`example_3.cpp`](example_3.cpp))

```cpp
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
```

## Practice

1. Find the minimum number of platforms needed for a train timetable.
2. Merge overlapping meetings and find free slots for a team.
3. Find the minimum ship capacity to deliver packages within D days.
4. Prove (or disprove with an example) that greedy coin change works for coins {1, 3, 4}.

---

[⬅ Day 114](../Day-114-Dynamic-Programming/README.md) · [🏠 Home](../README.md) · [Day 116 ➡](../Day-116-C-Concept-Questions-with-Code-Proofs/README.md)
