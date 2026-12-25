# Day 036 · Classic Array Algorithms: Searching, Sorting and Problems

_Arrays and Strings_

## Search and sort by hand (for understanding) — use the library in real code
| Algorithm | Time | Library |
|-----------|------|---------|
| linear search | O(n) | `std::find` |
| binary search | O(log n), sorted input | `std::binary_search`, `lower_bound` |
| bubble / insertion / selection sort | O(n²) | — |
| merge sort / quick sort | O(n log n) | `std::sort` (introsort), `std::stable_sort` |

## Interview favourites
Kadane (maximum subarray), two pointers (pair with sum, remove duplicates), prefix sums, sliding window, Dutch national flag, rotation by reversal, Boyer–Moore majority vote.

## Examples

### Example 1: Binary search, insertion sort and merge sort written by hand  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <vector>

int binarySearch(const std::vector<int>& a, int key) {
    int lo = 0, hi = static_cast<int>(a.size()) - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[static_cast<std::size_t>(mid)] == key) return mid;
        if (a[static_cast<std::size_t>(mid)] < key) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}

void insertionSort(std::vector<int>& a) {
    for (std::size_t i = 1; i < a.size(); ++i) {
        int key = a[i];
        std::size_t j = i;
        while (j > 0 && a[j - 1] > key) { a[j] = a[j - 1]; --j; }
        a[j] = key;
    }
}

void mergeSort(std::vector<int>& a, std::vector<int>& tmp, std::size_t lo, std::size_t hi) {    // [lo, hi)
    if (hi - lo < 2) return;
    std::size_t mid = lo + (hi - lo) / 2;
    mergeSort(a, tmp, lo, mid);
    mergeSort(a, tmp, mid, hi);
    std::size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) tmp[k++] = a[i] <= a[j] ? a[i++] : a[j++];
    while (i < mid) tmp[k++] = a[i++];
    while (j < hi) tmp[k++] = a[j++];
    for (k = lo; k < hi; ++k) a[k] = tmp[k];
}

int main() {
    std::vector<int> a{64, 25, 12, 22, 11, 90, 3}, b = a;
    insertionSort(a);
    std::vector<int> tmp(b.size());
    mergeSort(b, tmp, 0, b.size());
    for (int x : a) std::cout << x << ' ';
    std::cout << "(insertion) | ";
    for (int x : b) std::cout << x << ' ';
    std::cout << "(merge)\nbinary search 22 -> index " << binarySearch(a, 22) << ", 50 -> " << binarySearch(a, 50) << '\n';
}
```

### Example 2: Kadane, prefix sums and two pointers  ([`example_2.cpp`](example_2.cpp))

```cpp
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
```

### Example 3: Rotation, majority vote and the Dutch national flag  ([`example_3.cpp`](example_3.cpp))

```cpp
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
```

## Practice

1. Find the first and last positions of a key in a sorted array.
2. Move all zeros to the end keeping the order.
3. Find the equilibrium index of an array.
4. Best time to buy and sell a stock once.

---

[⬅ Day 035](../Day-035-Multi-Dimensional-Data-Matrices-and-Grids/README.md) · [🏠 Home](../README.md) · [Day 037 ➡](../Day-037-std-string-Creation-Operations-and-Searching/README.md)
