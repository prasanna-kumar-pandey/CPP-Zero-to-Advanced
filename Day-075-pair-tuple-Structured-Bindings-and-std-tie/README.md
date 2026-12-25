# Day 075 · pair, tuple, Structured Bindings and std::tie

_The Standard Template Library_

- `std::pair<A, B>`: `.first`, `.second`, `std::make_pair`, comparison is lexicographic.
- `std::tuple<A, B, C...>`: `std::get<0>(t)`, `std::get<double>(t)` (by type, if unique), `std::tuple_size_v`, `std::apply(f, tuple)`, `std::tuple_cat`.
- **Structured bindings** (C++17): `auto [a, b, c] = t;` — also for structs and arrays.
- `std::tie(a, b) = f();` assigns to existing variables; `std::tie(x.a, x.b) < std::tie(y.a, y.b)` is a classic way to write comparisons (now `<=>` is easier).
- Prefer a named `struct` when the meaning of the fields matters.

## Examples

### Example 1: pair and tuple basics  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <cmath>
#include <iostream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

std::tuple<double, double, double> powerTriangle(double v, double i, double pf) {
    double s = v * i;
    return {s * pf, s * std::sqrt(1 - pf * pf), s};
}

int main() {
    std::pair<std::string, int> roll{"Kavya", 101};
    auto p2 = std::make_pair(std::string("Lakshay"), 102);
    std::cout << roll.first << ' ' << roll.second << " | " << p2.first << ' ' << p2.second << " | less? " << std::boolalpha << (roll < p2) << '\n';
    auto t = powerTriangle(230, 10, 0.8);
    std::cout << "P " << std::get<0>(t) << ", Q " << std::get<1>(t) << ", S " << std::get<2>(t) << ", size " << std::tuple_size_v<decltype(t)> << '\n';
    std::tuple<std::string, int, double> rec{"EM-7", 3, 412.5};
    std::cout << "by type: " << std::get<std::string>(rec) << ' ' << std::get<double>(rec) << '\n';
    auto joined = std::tuple_cat(rec, std::make_tuple('R'));
    std::cout << "tuple_cat size " << std::tuple_size_v<decltype(joined)> << '\n';
}
```

### Example 2: Structured bindings with tuples, structs, arrays and maps  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <array>
#include <iostream>
#include <map>
#include <string>
#include <tuple>

struct Reading { std::string meter; double kwh; bool estimated; };

std::tuple<bool, std::string> validate(double v) { return v < 207 || v > 253 ? std::tuple{false, "out of range"} : std::tuple{true, "ok"}; }

int main() {
    auto [ok, why] = validate(262);
    std::cout << "valid: " << std::boolalpha << ok << " (" << why << ")\n";
    Reading r{"EM-9", 98.5, true};
    auto& [meter, kwh, est] = r;                    // references into r
    kwh += 1.5;
    std::cout << meter << ' ' << r.kwh << " estimated " << est << '\n';
    std::array<int, 3> rgb{255, 128, 0};
    auto [red, green, blue] = rgb;
    std::cout << "rgb " << red << ',' << green << ',' << blue << '\n';
    std::map<std::string, int> stock{{"MCB", 40}, {"RCCB", 12}};
    for (const auto& [item, qty] : stock) std::cout << item << ':' << qty << ' ';
    if (auto [it, inserted] = stock.insert({"MCB", 99}); !inserted) std::cout << "\nMCB already present with " << it->second << '\n';
}
```

### Example 3: std::tie, std::apply and tuple-based comparisons  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <string>
#include <tuple>
#include <vector>

struct Student {
    std::string name;
    std::string branch;
    double cgpa;
};

double weightedScore(double theory, double lab, double project) { return 0.5 * theory + 0.3 * lab + 0.2 * project; }

int main() {
    int q, r;
    std::tie(q, r) = std::make_tuple(47 / 5, 47 % 5);             // assign to existing variables
    std::cout << "47 = 5 x " << q << " + " << r << '\n';
    auto marks = std::make_tuple(78.0, 90.0, 85.0);
    std::cout << "weighted score " << std::apply(weightedScore, marks) << '\n';   // unpack a tuple into a call
    std::vector<Student> list{{"Pooja", "EE", 8.9}, {"Qasim", "CS", 9.2}, {"Riya", "EE", 9.4}, {"Sahil", "CS", 9.2}};
    std::sort(list.begin(), list.end(), [](const Student& a, const Student& b) {
        return std::tie(a.branch, b.cgpa, a.name) < std::tie(b.branch, a.cgpa, b.name);   // branch asc, cgpa desc, name asc
    });
    for (const auto& s : list) std::cout << s.branch << ' ' << s.cgpa << ' ' << s.name << '\n';
}
```

## Practice

1. Return the minimum, maximum and average of a vector as a tuple and unpack it.
2. Sort pairs (city, temperature) by temperature with `std::tie`.
3. Use `std::apply` to call a function with three arguments stored in a tuple.
4. When is a struct better than a tuple?

---

[⬅ Day 074](../Day-074-Container-Adapters-stack-queue-and-priority-queue/README.md) · [🏠 Home](../README.md) · [Day 076 ➡](../Day-076-The-Algorithm-Library-I-Searching-Counting-Sorting-and-Binary-Search/README.md)
