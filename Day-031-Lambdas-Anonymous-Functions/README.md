# Day 031 · Lambdas: Anonymous Functions

_Functions_

## Syntax
```cpp
auto add = [](int a, int b) { return a + b; };
[capture](parameters) -> returnType { body }
```
| Capture | Meaning |
|---------|---------|
| `[]` | nothing |
| `[x]` / `[&x]` | x by value / by reference |
| `[=]` / `[&]` | everything used, by value / by reference |
| `[this]`, `[*this]` | the object (by pointer / copy) |
| `[n = 0]` | init-capture (C++14): a new variable owned by the lambda |
- `mutable` lets a by-value capture change inside the lambda.
- **Generic lambdas**: `[](auto x) { ... }` (C++14), template lambdas `[]<typename T>(T x)` (C++20).
- Capturing by reference a local that dies before the lambda runs → **dangling reference**.
- Pass lambdas to algorithms (`std::sort`, `std::count_if`) or store them in `std::function<int(int)>`.

## Examples

### Example 1: Lambdas with algorithms  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<int> loads{42, 87, 15, 66, 93, 28, 71};
    std::sort(loads.begin(), loads.end(), [](int a, int b) { return a > b; });
    std::cout << "descending:";
    for (int x : loads) std::cout << ' ' << x;
    int limit = 60;
    auto heavy = std::count_if(loads.begin(), loads.end(), [limit](int x) { return x > limit; });
    std::cout << "\nabove " << limit << ": " << heavy << '\n';

    std::vector<std::string> names{"Kavya", "Om", "Bhavesh", "Ira"};
    std::sort(names.begin(), names.end(), [](const std::string& a, const std::string& b) { return a.size() < b.size(); });
    std::for_each(names.begin(), names.end(), [](const std::string& n) { std::cout << n << ' '; });
    std::cout << '\n';
    auto square = [](auto x) { return x * x; };          // generic lambda
    std::cout << square(7) << ' ' << square(1.5) << '\n';
}
```

### Example 2: Captures: by value, by reference, init-capture and mutable  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <functional>
#include <iostream>

int main() {
    int total = 0, step = 5;
    auto addByRef = [&total](int x) { total += x; };          // modifies the outer variable
    auto copyStep = [step]() { return step * 2; };             // copy taken now
    step = 100;
    addByRef(10); addByRef(20);
    std::cout << "total " << total << ", copyStep() " << copyStep() << " (captured the old step)\n";

    auto counter = [n = 0]() mutable { return ++n; };          // the lambda owns its own n
    std::cout << counter() << ' ' << counter() << ' ' << counter() << '\n';

    std::function<double(double)> converter = [](double c) { return c * 9 / 5 + 32; };
    std::cout << "37 C = " << converter(37) << " F\n";
    converter = [](double km) { return km * 0.621371; };       // same std::function, new behaviour
    std::cout << "10 km = " << converter(10) << " miles\n";
}
```

### Example 3: Functions that return lambdas (closures)  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <functional>
#include <iostream>
#include <vector>

std::function<double(double)> makeTariff(double perUnit, double fixedCharge) {
    return [=](double units) { return fixedCharge + units * perUnit; };    // copies the parameters
}

auto makeThreshold(double limit) {
    return [limit](double v) { return v > limit; };
}

int main() {
    auto domestic = makeTariff(4.5, 100), commercial = makeTariff(7.8, 250);
    for (double u : {50.0, 200.0, 500.0}) std::cout << u << " units: domestic " << domestic(u) << ", commercial " << commercial(u) << '\n';
    auto overVoltage = makeThreshold(253);
    std::vector<double> v{229, 255, 241, 260};
    int count = 0;
    for (double x : v) count += overVoltage(x);
    std::cout << count << " readings above 253 V\n";
    auto compose = [](auto f, auto g) { return [=](auto x) { return f(g(x)); }; };
    auto plusTaxAfterDiscount = compose([](double x) { return x * 1.18; }, [](double x) { return x - 100; });
    std::cout << "(1000 - 100) * 1.18 = " << plusTaxAfterDiscount(1000.0) << '\n';
}
```

## Practice

1. Sort students (name, marks) by marks descending with a lambda.
2. Write a lambda that counts vowels in a string.
3. Make `makeMultiplier(k)` that returns a lambda multiplying by k.
4. Show a dangling-reference bug with `[&]` captured in a returned lambda.

---

[⬅ Day 030](../Day-030-Recursion/README.md) · [🏠 Home](../README.md) · [Day 032 ➡](../Day-032-Header-Files-and-Multi-File-Programs/README.md)
