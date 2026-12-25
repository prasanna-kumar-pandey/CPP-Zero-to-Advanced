# Day 079 · Ranges and Views (C++20)

_The Standard Template Library_

## Ranges
`std::ranges::sort(v)`, `std::ranges::find(v, x)`, `std::ranges::count_if(v, pred)` — take the whole container, support **projections** and give better errors.

## Views: lazy pipelines
```cpp
auto r = v | std::views::filter(isValid)
           | std::views::transform(toKw)
           | std::views::take(5);
```
- Views don't copy data; elements are computed when you iterate (lazy).
- Common views: `filter`, `transform`, `take`, `drop`, `take_while`, `drop_while`, `reverse`, `iota(a, b)`, `keys`, `values`, `elements<N>`, `split`, `join`, `common`.
- To store the result, construct a container: `std::vector<int> out(r.begin(), r.end());` (C++23 adds `std::ranges::to`).
- A view must not outlive the container it looks at.

## Examples

### Example 1: Range algorithms with projections  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Feeder { std::string name; double mw; int outages; };

int main() {
    std::vector<Feeder> f{{"North", 4.2, 3}, {"South", 3.7, 0}, {"East", 5.1, 7}, {"West", 2.9, 1}};
    std::ranges::sort(f, std::ranges::greater{}, &Feeder::mw);            // sort by load, descending
    for (const auto& x : f) std::cout << x.name << ' ' << x.mw << "  ";
    auto worst = std::ranges::max_element(f, {}, &Feeder::outages);
    std::cout << "\nmost outages: " << worst->name << '\n';
    auto it = std::ranges::find(f, "West", &Feeder::name);
    std::cout << "West carries " << it->mw << " MW\n";
    std::cout << "feeders with outages: " << std::ranges::count_if(f, [](int o) { return o > 0; }, &Feeder::outages) << '\n';
}
```

### Example 2: View pipelines: filter, transform, take and iota  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <ranges>
#include <vector>

int main() {
    std::vector<double> readings{229.5, -1, 255.1, 231.0, 0, 262.4, 230.2, 241.7, 228.3};
    auto valid = [](double v) { return v > 100; };
    auto deviation = [](double v) { return v - 230.0; };
    for (double d : readings | std::views::filter(valid) | std::views::transform(deviation) | std::views::take(4))
        std::cout << d << ' ';
    std::cout << "\nsquares of odd numbers below 20:";
    for (int x : std::views::iota(1, 20) | std::views::filter([](int n) { return n % 2; }) | std::views::transform([](int n) { return n * n; }))
        std::cout << ' ' << x;
    std::cout << "\nreversed, skipping the first two:";
    for (double v : readings | std::views::reverse | std::views::drop(2)) std::cout << ' ' << v;
    auto r = readings | std::views::filter(valid);
    std::vector<double> stored(r.begin(), r.end());          // materialise a view into a container
    std::cout << "\nstored " << stored.size() << " valid readings\n";
}
```

### Example 3: Views over maps and strings: keys, values, split and take_while  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <map>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

int main() {
    std::map<std::string, double> stock{{"MCB", 40}, {"RCCB", 12}, {"Fuse", 150}, {"Isolator", 6}};
    std::cout << "items:";
    for (const auto& k : stock | std::views::keys) std::cout << ' ' << k;
    double total = 0;
    for (double q : stock | std::views::values) total += q;
    std::cout << "\ntotal quantity " << total << '\n';
    std::string_view csv = "EM-104,Sector 7,231.4,12.8,OK";
    for (auto part : csv | std::views::split(',')) std::cout << '[' << std::string_view(part.begin(), part.end()) << "] ";
    std::cout << "\nreadings until the first fault:";
    std::vector<int> v{230, 231, 229, 0, 232, 233};
    for (int x : v | std::views::take_while([](int a) { return a > 0; })) std::cout << ' ' << x;
    std::cout << '\n';
}
```

## Practice

1. Print the first 10 prime numbers using `views::iota` and `views::filter`.
2. Use `views::transform` to convert a vector of Celsius values to Fahrenheit lazily.
3. Split a sentence into words with `views::split` and count them.
4. Why can a view become dangling?

---

[⬅ Day 078](../Day-078-Function-Objects-std-function-std-bind-and-std-invoke/README.md) · [🏠 Home](../README.md) · [Day 080 ➡](../Day-080-STL-Practice-Day-Solving-Problems-with-Containers-and-Algorithms/README.md)
