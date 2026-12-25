# Day 078 · Function Objects, std::function, std::bind and std::invoke

_The Standard Template Library_

## Callables in C++
Function pointers, lambdas, **function objects** (classes with `operator()`), member function pointers.
- Standard functors (`<functional>`): `std::plus<>`, `minus`, `multiplies`, `greater<>`, `less<>`, `equal_to`, `logical_and`, `negate`…
- `std::function<R(Args...)>`: type-erased wrapper that can hold **any** callable with that signature (small overhead; may allocate).
- `std::bind(f, args...)` with placeholders `_1, _2` — mostly replaced by lambdas.
- `std::invoke(f, args...)` calls anything uniformly, including member pointers: `std::invoke(&Meter::kwh, m)`.
- `std::mem_fn`, `std::not_fn`, `std::bind_front` (C++20).

## Examples

### Example 1: Function objects with state and standard functors  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <algorithm>
#include <functional>
#include <iostream>
#include <numeric>
#include <vector>

class OutOfBand {                                   // a function object remembers its configuration
public:
    OutOfBand(double nominal, double tolerance) : lo_(nominal * (1 - tolerance)), hi_(nominal * (1 + tolerance)) {}
    bool operator()(double v) { bool bad = v < lo_ || v > hi_; seen_ += bad; return bad; }
    int seen() const { return seen_; }
private:
    double lo_, hi_;
    int seen_ = 0;
};

int main() {
    std::vector<double> v{229.5, 255.1, 231.0, 198.4, 262.4, 230.2};
    OutOfBand check(230, 0.10);
    auto n = std::count_if(v.begin(), v.end(), std::ref(check));    // std::ref: use our object, not a copy
    std::cout << n << " readings out of band, functor counted " << check.seen() << '\n';
    std::vector<int> a{5, 2, 9, 1};
    std::sort(a.begin(), a.end(), std::greater<>());
    std::cout << "descending " << a[0] << ' ' << a[1] << ' ' << a[2] << ' ' << a[3] << '\n';
    std::cout << "product " << std::accumulate(a.begin(), a.end(), 1, std::multiplies<>()) << '\n';
    std::vector<int> neg(a.size());
    std::transform(a.begin(), a.end(), neg.begin(), std::negate<>());
    std::cout << "negated first " << neg[0] << '\n';
}
```

### Example 2: std::function: a table of commands and a callback list  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <cmath>
#include <functional>
#include <iostream>
#include <map>
#include <string>
#include <vector>

double addTax(double x) { return x * 1.18; }
struct Discount { double pct; double operator()(double x) const { return x * (1 - pct / 100); } };

int main() {
    std::map<std::string, std::function<double(double)>> ops{
        {"tax", addTax},                                   // function pointer
        {"festive", Discount{10}},                         // function object
        {"round", [](double x) { return std::round(x); }}, // lambda
    };
    double price = 1999;
    for (const char* step : {"festive", "tax", "round"}) {
        price = ops.at(step)(price);
        std::cout << step << " -> " << price << '\n';
    }
    std::vector<std::function<void(double)>> onFrequency;
    onFrequency.emplace_back([](double f) { if (f < 49.8) std::cout << "  shed load at " << f << " Hz\n"; });
    onFrequency.emplace_back([](double f) { std::cout << "  log " << f << " Hz\n"; });
    for (double f : {50.01, 49.72}) for (auto& cb : onFrequency) cb(f);
}
```

### Example 3: std::invoke, member pointers, bind_front and not_fn  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

struct Meter {
    std::string id;
    double kwh;
    double bill(double rate) const { return kwh * rate; }
    bool heavy() const { return kwh > 200; }
};

double tariff(double fixed, double rate, double units) { return fixed + rate * units; }

int main() {
    Meter m{"EM-3", 245};
    std::cout << "invoke a member function: " << std::invoke(&Meter::bill, m, 6.5) << '\n';
    std::cout << "invoke a data member: " << std::invoke(&Meter::kwh, m) << '\n';
    auto domestic = std::bind_front(tariff, 100.0, 4.5);           // fix the first two arguments
    std::cout << "domestic tariff for 300 units: " << domestic(300) << '\n';
    using namespace std::placeholders;
    auto perUnitOnly = std::bind(tariff, 0.0, _1, 200.0);          // old style: placeholders
    std::cout << "rate 7 for 200 units, no fixed charge: " << perUnitOnly(7.0) << '\n';
    std::vector<Meter> meters{{"EM-1", 120}, {"EM-2", 340}, {"EM-3", 245}, {"EM-4", 80}};
    auto light = std::count_if(meters.begin(), meters.end(), std::not_fn(std::mem_fn(&Meter::heavy)));
    std::cout << light << " light consumers\n";
}
```

## Practice

1. Write a function object `Clamp(lo, hi)` and use it with `std::transform`.
2. Store three different callables in a `std::vector<std::function<int(int)>>` and apply them in sequence.
3. Replace a `std::bind` expression with a lambda.
4. Use `std::invoke` to call a member function through a pointer to member.

---

[⬅ Day 077](../Day-077-The-Algorithm-Library-II-Transforming-Removing-Partitioning-and-Numeric-Algorithms/README.md) · [🏠 Home](../README.md) · [Day 079 ➡](../Day-079-Ranges-and-Views-C-20/README.md)
