# Day 048 · Constructors: Default, Parameterized, Initializer Lists, Delegating and explicit

_Object-Oriented Programming_

## Constructors
```cpp
class Motor {
public:
    Motor() = default;                                     // default constructor
    Motor(std::string model, double kw) : model_(std::move(model)), kw_(kw) {}   // member initializer list
    Motor(double kw) : Motor("generic", kw) {}             // delegating constructor
private:
    std::string model_ = "unknown";                        // default member initializer
    double kw_ = 0;
};
```
- **Initializer lists** initialize members directly (assignment in the body would first default-construct them). They are **required** for `const` members, references and members without default constructors.
- Members are initialized in **declaration order**, not in the order written in the list (`-Wreorder` warns).
- If you write any constructor, the compiler no longer generates the default one (`= default` brings it back).
- `explicit` stops implicit conversions: `void f(Motor m); f(7.5);` compiles only without `explicit`.
- Aggregate/designated initialization for simple structs: `Point p{.x = 1, .y = 2};` (C++20).

## Examples

### Example 1: Constructor overloading, initializer lists and delegation  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <format>
#include <iostream>
#include <string>

class Motor {
public:
    Motor() = default;
    Motor(std::string model, double kw, int poles, double hz) : model_(std::move(model)), kw_(kw), poles_(poles), hz_(hz) {
        std::cout << "  main constructor: " << model_ << '\n';
    }
    Motor(std::string model, double kw) : Motor(std::move(model), kw, 4, 50) {}   // delegating
    explicit Motor(double kw) : Motor("generic", kw) {}

    double syncRpm() const { return 120 * hz_ / poles_; }
    std::string describe() const { return std::format("{} {:.1f} kW {}-pole {:.0f} Hz -> {:.0f} rpm", model_, kw_, poles_, hz_, syncRpm()); }

private:
    std::string model_ = "unknown";
    double kw_ = 0;
    int poles_ = 4;
    double hz_ = 50;
};

int main() {
    Motor a("IM-A", 7.5, 2, 50), b("IM-B", 11), c(3.7), d;
    for (const Motor& m : {a, b, c, d}) std::cout << m.describe() << '\n';
    // Motor e = 5.5;   error: the constructor is explicit, no implicit double -> Motor
}
```

### Example 2: const members, references and initialization order  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <string>

class Meter {
public:
    Meter(std::string id, const std::string& site, double multiplier)
        : id_(std::move(id)), site_(site), multiplier_(multiplier), label_(id_ + "@" + site_) {}   // order = declaration order
    double energy(double raw) const { return raw * multiplier_; }
    const std::string& label() const { return label_; }
private:
    const std::string id_;            // const member: must be set in the initializer list
    const std::string& site_;         // reference member: must be bound in the initializer list
    const double multiplier_;
    std::string label_;               // declared last, so id_ and site_ are ready when it is built
};

int main() {
    std::string site = "Substation-3";
    Meter m("EM-77", site, 40.0);     // CT ratio multiplier
    std::cout << m.label() << " reads " << m.energy(12.5) << " kWh\n";
}
```

### Example 3: Aggregates, designated initializers and the cost of assignment in the body  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <string>

struct Point { double x = 0, y = 0; };
struct Line { Point from, to; std::string label = "line"; };

struct Noisy {
    Noisy() { std::cout << "    Noisy default-constructed\n"; }
    Noisy(int) { std::cout << "    Noisy(int)\n"; }
    Noisy& operator=(int) { std::cout << "    Noisy assigned\n"; return *this; }
};

struct ByAssignment { Noisy n; ByAssignment() { n = 5; } };     // default-construct THEN assign
struct ByInitList { Noisy n; ByInitList() : n(5) {} };          // construct once

int main() {
    Point p{.x = 1.5, .y = -2};                                  // C++20 designated initializers
    Line l{.from = {0, 0}, .to = p};
    std::cout << l.label << " from (" << l.from.x << "," << l.from.y << ") to (" << l.to.x << "," << l.to.y << ")\n";
    std::cout << "assignment in the body:\n";
    ByAssignment a;
    std::cout << "initializer list:\n";
    ByInitList b;
}
```

## Practice

1. Write a `Time` class with constructors (h, m, s), (h, m) and (h) using delegation.
2. Add a `const` member to a class and initialize it correctly.
3. Show that `explicit` prevents `Motor m = 5.5;`.
4. What happens if the initializer list order differs from the declaration order?

---

[⬅ Day 047](../Day-047-Classes-and-Objects-struct-vs-class-Members-and-Access/README.md) · [🏠 Home](../README.md) · [Day 049 ➡](../Day-049-Destructors-Object-Lifetime-and-RAII-Classes/README.md)
