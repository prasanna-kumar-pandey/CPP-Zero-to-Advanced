# Day 112 · Sorting Algorithms Implemented as Templates

_Data Structures and Algorithms in C++_

| Algorithm | Best | Average | Worst | Stable | Extra space |
|-----------|------|---------|-------|--------|-------------|
| bubble / insertion | O(n) | O(n²) | O(n²) | yes | O(1) |
| selection | O(n²) | O(n²) | O(n²) | no | O(1) |
| merge sort | O(n log n) | O(n log n) | O(n log n) | yes | O(n) |
| quick sort | O(n log n) | O(n log n) | O(n²) | no | O(log n) |
| heap sort | O(n log n) | O(n log n) | O(n log n) | no | O(1) |
| counting / radix | O(n + k) | O(n + k) | O(n + k) | yes | O(n + k) |
`std::sort` is **introsort**: quick sort, switching to heap sort when recursion gets too deep and to insertion sort for small ranges.

## Examples

### Example 1: Insertion, merge, quick and heap sort as generic templates  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <algorithm>
#include <functional>
#include <iostream>
#include <random>
#include <string>
#include <vector>

template <typename It, typename Cmp = std::less<>>
void insertionSort(It first, It last, Cmp cmp = {}) {
    for (It i = first; i != last; ++i)
        for (It j = i; j != first && cmp(*j, *std::prev(j)); --j) std::iter_swap(j, std::prev(j));
}

template <typename T, typename Cmp = std::less<>>
void mergeSort(std::vector<T>& v, std::size_t lo, std::size_t hi, std::vector<T>& tmp, Cmp cmp = {}) {
    if (hi - lo < 2) return;
    std::size_t mid = (lo + hi) / 2;
    mergeSort(v, lo, mid, tmp, cmp);
    mergeSort(v, mid, hi, tmp, cmp);
    std::size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) tmp[k++] = cmp(v[j], v[i]) ? v[j++] : v[i++];   // '<=' behaviour keeps it stable
    while (i < mid) tmp[k++] = v[i++];
    while (j < hi) tmp[k++] = v[j++];
    std::copy(tmp.begin() + static_cast<long>(lo), tmp.begin() + static_cast<long>(hi), v.begin() + static_cast<long>(lo));
}

template <typename It>
void quickSort(It first, It last) {
    if (last - first < 2) return;
    auto pivot = *(first + (last - first) / 2);
    It mid1 = std::partition(first, last, [&](const auto& x) { return x < pivot; });
    It mid2 = std::partition(mid1, last, [&](const auto& x) { return !(pivot < x); });   // three-way: handles duplicates
    quickSort(first, mid1);
    quickSort(mid2, last);
}

template <typename It>
void heapSort(It first, It last) { std::make_heap(first, last); std::sort_heap(first, last); }

int main() {
    std::mt19937 gen(9);
    std::vector<int> base(30);
    for (auto& x : base) x = static_cast<int>(gen() % 100);
    auto expected = base;
    std::sort(expected.begin(), expected.end());
    auto a = base, b = base, c = base, d = base;
    insertionSort(a.begin(), a.end());
    std::vector<int> tmp(b.size());
    mergeSort(b, 0, b.size(), tmp);
    quickSort(c.begin(), c.end());
    heapSort(d.begin(), d.end());
    std::cout << std::boolalpha << "insertion " << (a == expected) << ", merge " << (b == expected) << ", quick " << (c == expected) << ", heap " << (d == expected) << '\n';
    for (int x : expected) std::cout << x << ' ';
    std::vector<std::string> names{"Ravi", "Anu", "Sona", "Dev", "Ira"};
    insertionSort(names.begin(), names.end(), std::greater<>());
    std::cout << "\nnames descending:";
    for (const auto& n : names) std::cout << ' ' << n;
    std::cout << '\n';
}
```

### Example 2: Counting sort and radix sort for integers, and comparing speeds  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <algorithm>
#include <chrono>
#include <iostream>
#include <random>
#include <vector>

void countingSort(std::vector<int>& v, int maxValue) {           // values in 0..maxValue
    std::vector<int> count(static_cast<std::size_t>(maxValue) + 1);
    for (int x : v) ++count[static_cast<std::size_t>(x)];
    std::size_t k = 0;
    for (int value = 0; value <= maxValue; ++value)
        for (int c = 0; c < count[static_cast<std::size_t>(value)]; ++c) v[k++] = value;
}

void radixSort(std::vector<unsigned>& v) {                        // LSD radix, one byte at a time
    std::vector<unsigned> out(v.size());
    for (int shift = 0; shift < 32; shift += 8) {
        std::size_t count[257]{};
        for (unsigned x : v) ++count[((x >> shift) & 0xFF) + 1];
        for (int i = 0; i < 256; ++i) count[i + 1] += count[i];
        for (unsigned x : v) out[count[(x >> shift) & 0xFF]++] = x;
        v.swap(out);
    }
}

int main() {
    std::mt19937 gen(3);
    std::vector<int> marks(200'000);
    for (auto& m : marks) m = static_cast<int>(gen() % 101);       // exam marks 0..100
    auto check = marks;
    auto t0 = std::chrono::steady_clock::now();
    countingSort(marks, 100);
    auto t1 = std::chrono::steady_clock::now();
    std::sort(check.begin(), check.end());
    auto t2 = std::chrono::steady_clock::now();
    std::cout << std::boolalpha << "counting sort correct: " << (marks == check) << ", faster than std::sort for small ranges: " << ((t1 - t0) < (t2 - t1)) << '\n';
    std::vector<unsigned> ids(100'000);
    for (auto& x : ids) x = static_cast<unsigned>(gen());
    auto ids2 = ids;
    radixSort(ids);
    std::sort(ids2.begin(), ids2.end());
    std::cout << "radix sort correct: " << (ids == ids2) << '\n';
}
```

## Practice

1. Make quick sort use insertion sort for ranges shorter than 16.
2. Count inversions in an array with a modified merge sort.
3. Sort a vector of structs stably by two keys.
4. Which algorithm would you use to sort 10 million phone numbers? Why?

---

[⬅ Day 111](../Day-111-Binary-Search-Trees-Traversals-and-a-Min-Heap-by-Hand/README.md) · [🏠 Home](../README.md) · [Day 113 ➡](../Day-113-Graph-Algorithms-BFS-DFS-Topological-Sort-Dijkstra-and-Union-Find/README.md)
