# Day 076 · The Algorithm Library I: Searching, Counting, Sorting and Binary Search

_The Standard Template Library_

## Non-modifying
`find`, `find_if`, `count`, `count_if`, `all_of`, `any_of`, `none_of`, `for_each`, `equal`, `mismatch`, `search`, `adjacent_find`, `min_element`, `max_element`, `minmax_element`.

## Sorting
| Algorithm | Notes |
|-----------|-------|
| `sort` | O(n log n), not stable (introsort) |
| `stable_sort` | keeps the order of equal elements |
| `partial_sort` | only the first k elements sorted |
| `nth_element` | puts the k-th element in place in O(n) average (median, percentiles) |
| `is_sorted` | check |

## Binary search on sorted ranges
`binary_search` (bool), `lower_bound` (first ≥ x), `upper_bound` (first > x), `equal_range`.

C++20 adds **range versions** in `std::ranges::`: `std::ranges::sort(v)` — no begin/end, and **projections**: `std::ranges::sort(people, {}, &Person::age)`.

## Examples

### Example 1: find, count, all_of/any_of and min/max  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<double> v{229.5, 255.1, 231.0, 198.4, 262.4, 230.2, 241.7};
    auto it = std::find_if(v.begin(), v.end(), [](double x) { return x > 253; });
    std::cout << "first over-voltage " << *it << " at index " << it - v.begin() << '\n';
    std::cout << "count outside 207..253: " << std::count_if(v.begin(), v.end(), [](double x) { return x < 207 || x > 253; }) << '\n';
    std::cout << std::boolalpha << "all positive " << std::all_of(v.begin(), v.end(), [](double x) { return x > 0; })
              << ", any below 200 " << std::any_of(v.begin(), v.end(), [](double x) { return x < 200; })
              << ", none above 300 " << std::none_of(v.begin(), v.end(), [](double x) { return x > 300; }) << '\n';
    auto [mn, mx] = std::minmax_element(v.begin(), v.end());
    std::cout << "min " << *mn << ", max " << *mx << '\n';
    std::vector<int> a{1, 2, 3, 4}, b{1, 2, 9, 4};
    auto [pa, pb] = std::mismatch(a.begin(), a.end(), b.begin());
    std::cout << "first difference: " << *pa << " vs " << *pb << ", equal? " << std::equal(a.begin(), a.end(), b.begin()) << '\n';
}
```

### Example 2: sort, stable_sort, partial_sort and nth_element  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Student { std::string name; int marks; };

int main() {
    std::vector<Student> s{{"Arjun", 78}, {"Bela", 92}, {"Charu", 78}, {"Dev", 85}, {"Esha", 92}, {"Farhan", 64}};
    std::stable_sort(s.begin(), s.end(), [](const Student& a, const Student& b) { return a.marks > b.marks; });
    std::cout << "stable sort by marks (ties keep input order):";
    for (const auto& x : s) std::cout << ' ' << x.name << '(' << x.marks << ')';
    std::vector<int> loads{42, 87, 15, 66, 93, 28, 71, 55, 39, 80};
    std::partial_sort(loads.begin(), loads.begin() + 3, loads.end(), std::greater<>());
    std::cout << "\ntop 3 loads: " << loads[0] << ' ' << loads[1] << ' ' << loads[2] << '\n';
    std::vector<int> data{42, 87, 15, 66, 93, 28, 71, 55, 39, 80, 12};
    auto mid = data.begin() + static_cast<long>(data.size() / 2);
    std::nth_element(data.begin(), mid, data.end());           // O(n): median without a full sort
    std::cout << "median " << *mid << ", sorted? " << std::boolalpha << std::is_sorted(data.begin(), data.end()) << '\n';
    std::ranges::sort(s, {}, &Student::name);                  // C++20 ranges with a projection
    std::cout << "by name:";
    for (const auto& x : s) std::cout << ' ' << x.name;
    std::cout << '\n';
}
```

### Example 3: Binary search: lower_bound, upper_bound and equal_range  ([`example_3.cpp`](example_3.cpp))

```cpp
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
```

## Practice

1. Find the 90th percentile of 1000 random readings with `nth_element`.
2. Sort strings by length, keeping alphabetical order for equal lengths (stable_sort).
3. Count values in [a, b] in a sorted vector with two binary searches.
4. Use `std::ranges::max_element` with a projection to find the oldest person.

---

[⬅ Day 075](../Day-075-pair-tuple-Structured-Bindings-and-std-tie/README.md) · [🏠 Home](../README.md) · [Day 077 ➡](../Day-077-The-Algorithm-Library-II-Transforming-Removing-Partitioning-and-Numeric-Algorithms/README.md)
