# Day 077 · The Algorithm Library II: Transforming, Removing, Partitioning and Numeric Algorithms

_The Standard Template Library_

## Modifying algorithms
`copy`, `copy_if`, `transform`, `replace`, `replace_if`, `fill`, `generate`, `iota`, `reverse`, `rotate`, `shuffle`, `unique`, `remove`, `remove_if`, `partition`, `stable_partition`, `swap_ranges`, `merge`, `set_union`, `set_intersection`, `set_difference`.

## remove doesn't remove!
`std::remove` moves the kept elements to the front and returns the new logical end; the container size doesn't change. Erase the tail: `v.erase(std::remove(...), v.end())` — or simply `std::erase(v, x)` / `std::erase_if(v, pred)` (C++20).

## Numeric (`<numeric>`)
`accumulate` (left fold), `reduce` (unordered, parallelisable), `transform_reduce`, `inner_product`, `partial_sum`, `inclusive_scan`, `exclusive_scan`, `adjacent_difference`, `iota`, `gcd`, `lcm`.

## Examples

### Example 1: transform, generate, iota, replace and the erase-remove idiom  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

void print(const char* label, const std::vector<double>& v) { std::cout << label << ':'; for (double x : v) std::cout << ' ' << x; std::cout << '\n'; }

int main() {
    std::vector<double> kw(6);
    std::iota(kw.begin(), kw.end(), 1.0);                       // 1, 2, 3, ...
    std::vector<double> amps(kw.size());
    std::transform(kw.begin(), kw.end(), amps.begin(), [](double p) { return std::round(p * 1000 / 230 * 100) / 100; });
    print("kW", kw);
    print("amps at 230 V", amps);
    std::mt19937 gen(3);
    std::vector<double> noisy(8);
    std::generate(noisy.begin(), noisy.end(), [&] { return static_cast<double>(std::uniform_int_distribution<int>(-2, 3)(gen)); });
    print("generated", noisy);
    std::replace_if(noisy.begin(), noisy.end(), [](double x) { return x < 0; }, 0.0);
    print("negatives replaced", noisy);
    auto newEnd = std::remove(noisy.begin(), noisy.end(), 0.0);
    std::cout << "after remove: size still " << noisy.size() << ", kept " << newEnd - noisy.begin() << '\n';
    noisy.erase(newEnd, noisy.end());
    print("after erase", noisy);
}
```

### Example 2: unique, reverse, rotate, partition and set operations  ([`example_2.cpp`](example_2.cpp))

```cpp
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
```

### Example 3: Numeric algorithms: accumulate, inner_product, partial_sum and adjacent_difference  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <functional>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

int main() {
    std::vector<double> hourlyKwh{2.1, 1.8, 1.7, 2.5, 4.2, 6.8, 7.1, 5.9};
    double total = std::accumulate(hourlyKwh.begin(), hourlyKwh.end(), 0.0);
    double peak = std::accumulate(hourlyKwh.begin(), hourlyKwh.end(), 0.0, [](double a, double b) { return std::max(a, b); });
    std::cout << "total " << total << " kWh, peak " << peak << " kWh\n";
    std::vector<double> rate{4, 4, 4, 6.5, 6.5, 9.5, 9.5, 9.5};
    std::cout << "cost = sum(kWh x rate) = Rs " << std::inner_product(hourlyKwh.begin(), hourlyKwh.end(), rate.begin(), 0.0) << '\n';
    std::vector<double> cumulative(hourlyKwh.size());
    std::partial_sum(hourlyKwh.begin(), hourlyKwh.end(), cumulative.begin());
    std::cout << "cumulative:";
    for (double c : cumulative) std::cout << ' ' << c;
    std::vector<double> change(hourlyKwh.size());
    std::adjacent_difference(hourlyKwh.begin(), hourlyKwh.end(), change.begin());
    std::cout << "\nramp (change per hour):";
    for (std::size_t i = 1; i < change.size(); ++i) std::cout << ' ' << change[i];
    std::vector<std::string> parts{"micro", "grid", "controller"};
    std::cout << "\njoined: " << std::accumulate(std::next(parts.begin()), parts.end(), parts[0], [](std::string a, const std::string& b) { return a + "-" + b; }) << '\n';
    std::cout << "transform_reduce sum of squares: " << std::transform_reduce(hourlyKwh.begin(), hourlyKwh.end(), 0.0, std::plus<>(), [](double x) { return x * x; }) << '\n';
}
```

## Practice

1. Normalise a vector so its values sum to 1 using `accumulate` and `transform`.
2. Remove all short words from a vector of strings with `erase_if`.
3. Compute a running average with `partial_sum`.
4. Why does `std::remove` not change the size of the container?

---

[⬅ Day 076](../Day-076-The-Algorithm-Library-I-Searching-Counting-Sorting-and-Binary-Search/README.md) · [🏠 Home](../README.md) · [Day 078 ➡](../Day-078-Function-Objects-std-function-std-bind-and-std-invoke/README.md)
