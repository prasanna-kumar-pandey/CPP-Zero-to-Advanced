# Day 051 · static Members, Friends and Singletons

_Object-Oriented Programming_

## static data members and functions
- One copy shared by all objects: counters, configuration, constants.
- `inline static int count = 0;` (C++17) defines it inside the class; before C++17 a definition in one `.cpp` was required.
- `static` member functions have no `this` and can only use static members; called as `ClassName::fn()`.

## friend
A `friend` function or class may access private members. Use sparingly — mainly for operators like `operator<<` that need private data but can't be members.

## Singletons
"Only one object" (logger, configuration): the **Meyers singleton** uses a function-local static (thread-safe since C++11). Prefer passing dependencies explicitly when possible — singletons are global state.

## Examples

### Example 1: static members: shared counters and factory functions  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <format>
#include <iostream>
#include <string>

class Ticket {
public:
    static Ticket issue(const std::string& passenger) { return Ticket(passenger); }   // static factory
    static int issued() { return issued_; }
    std::string text() const { return std::format("ticket #{} for {} at {}", number_, passenger_, counter); }
    static constexpr const char* counter = "Ambala Cantt";
private:
    explicit Ticket(std::string p) : passenger_(std::move(p)), number_(nextNumber_++) { ++issued_; }
    std::string passenger_;
    int number_;
    inline static int nextNumber_ = 1001;
    inline static int issued_ = 0;
};

int main() {
    std::cout << "issued: " << Ticket::issued() << '\n';
    auto a = Ticket::issue("Ritu"), b = Ticket::issue("Sameer"), c = Ticket::issue("Tanya");
    std::cout << a.text() << '\n' << b.text() << '\n' << c.text() << '\n';
    std::cout << "issued: " << Ticket::issued() << '\n';
}
```

### Example 2: friend functions and friend classes  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <cmath>
#include <iostream>

class Phasor {
public:
    Phasor(double re, double im) : re_(re), im_(im) {}
    friend double magnitude(const Phasor& p);                 // friend function
    friend class PhasorPrinter;                               // friend class
private:
    double re_, im_;
};

double magnitude(const Phasor& p) { return std::hypot(p.re_, p.im_); }

class PhasorPrinter {
public:
    static void print(const Phasor& p) {
        std::cout << p.re_ << (p.im_ < 0 ? " - j" : " + j") << std::abs(p.im_) << "  |" << magnitude(p) << "|\n";
    }
};

int main() {
    Phasor v(230, 0), z(8, -6);
    PhasorPrinter::print(v);
    PhasorPrinter::print(z);
}
```

### Example 3: A thread-safe Meyers singleton for configuration  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <map>
#include <string>

class Config {
public:
    static Config& instance() {
        static Config cfg;                    // created once, on first use, thread-safe
        return cfg;
    }
    Config(const Config&) = delete;
    Config& operator=(const Config&) = delete;
    const std::string& get(const std::string& key) const { return values_.at(key); }
    void set(const std::string& key, std::string v) { values_[key] = std::move(v); }
private:
    Config() { std::cout << "  (config loaded)\n"; values_ = {{"grid.voltage", "230"}, {"mode", "island"}}; }
    std::map<std::string, std::string> values_;
};

int main() {
    const std::string& v = Config::instance().get("grid.voltage");   // first use creates the object
    std::cout << "voltage " << v << '\n';
    Config::instance().set("mode", "grid-connected");
    std::cout << "mode " << Config::instance().get("mode") << ", same object: " << std::boolalpha << (&Config::instance() == &Config::instance()) << '\n';
}
```

## Practice

1. Give every `Employee` an auto-generated id with a static counter.
2. Write a friend `operator==` for a class with private data.
3. Write a Logger singleton and use it from two functions.
4. Why are singletons sometimes considered harmful?

---

[⬅ Day 050](../Day-050-this-const-Member-Functions-mutable-and-Method-Chaining/README.md) · [🏠 Home](../README.md) · [Day 052 ➡](../Day-052-Operator-Overloading-I-Arithmetic-Comparison-and-the-Spaceship-Operator/README.md)
