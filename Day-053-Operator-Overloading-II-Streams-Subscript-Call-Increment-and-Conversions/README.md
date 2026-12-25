# Day 053 · Operator Overloading II: Streams, Subscript, Call, Increment and Conversions

_Object-Oriented Programming_

| Operator | Typical signature |
|----------|-------------------|
| output `<<` | `friend std::ostream& operator<<(std::ostream&, const T&)` |
| input `>>` | `friend std::istream& operator>>(std::istream&, T&)` |
| subscript `[]` | `T& operator[](size_t)` and a `const` version (C++23 allows several arguments) |
| call `()` | makes a **function object** (functor) |
| `++x` / `x++` | `T& operator++()` / `T operator++(int)` |
| conversion | `explicit operator bool() const` |
| assignment `=` | see copy/move lessons |
`std::format` support for your types: specialise `std::formatter<T>`.

## Examples

### Example 1: Stream operators for a Date class  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iomanip>
#include <iostream>
#include <sstream>

class Date {
public:
    Date(int d = 1, int m = 1, int y = 2026) : d_(d), m_(m), y_(y) {}
    friend std::ostream& operator<<(std::ostream& os, const Date& dt) {
        return os << std::setfill('0') << std::setw(2) << dt.d_ << '-' << std::setw(2) << dt.m_ << '-' << dt.y_ << std::setfill(' ');
    }
    friend std::istream& operator>>(std::istream& is, Date& dt) {
        char a, b;
        int d, m, y;
        if (is >> d >> a >> m >> b >> y && a == '-' && b == '-' && m >= 1 && m <= 12 && d >= 1 && d <= 31) dt = Date(d, m, y);
        else is.setstate(std::ios::failbit);               // report bad input like built-in types do
        return is;
    }
private:
    int d_, m_, y_;
};

int main() {
    Date exam(14, 12, 2026);
    std::cout << "exam on " << exam << '\n';
    std::istringstream in("26-01-2027 31-13-2027");
    Date a, b;
    if (in >> a) std::cout << "read " << a << '\n';
    if (!(in >> b)) std::cout << "second date rejected (month 13)\n";
}
```

### Example 2: operator[], operator() and explicit operator bool  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <cmath>
#include <iostream>
#include <map>
#include <string>

class Polynomial {                              // operator() evaluates, operator[] gives coefficients
public:
    explicit Polynomial(std::map<int, double> c) : c_(std::move(c)) {}
    double operator()(double x) const { double s = 0; for (auto [p, k] : c_) s += k * std::pow(x, p); return s; }
    double operator[](int power) const { auto it = c_.find(power); return it == c_.end() ? 0 : it->second; }
private:
    std::map<int, double> c_;
};

class Breaker {
public:
    void close() { closed_ = true; }
    void trip() { closed_ = false; }
    explicit operator bool() const { return closed_; }    // explicit: works in if, but not as an int
private:
    bool closed_ = false;
};

int main() {
    Polynomial losses({{0, 1.2}, {2, 0.015}});            // P_loss = 1.2 + 0.015 I^2 (kW)
    for (double i : {10.0, 20.0, 40.0}) std::cout << "loss at " << i << " A = " << losses(i) << " kW\n";
    std::cout << "coefficient of I^2: " << losses[2] << ", of I^1: " << losses[1] << '\n';
    Breaker cb;
    cb.close();
    if (cb) std::cout << "breaker closed\n";
    cb.trip();
    std::cout << "after trip: " << (cb ? "closed" : "open") << '\n';
    // int n = cb;   error: explicit conversion prevents accidental use as a number
}
```

### Example 3: Increment operators and std::formatter for a custom type  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <format>
#include <iostream>

class Time {
public:
    Time(int h, int m) : minutes_(h * 60 + m) {}
    Time& operator++() { minutes_ = (minutes_ + 1) % 1440; return *this; }     // prefix: change, return *this
    Time operator++(int) { Time old = *this; ++*this; return old; }             // postfix: return the old value
    Time& operator+=(int m) { minutes_ = ((minutes_ + m) % 1440 + 1440) % 1440; return *this; }
    int hour() const { return minutes_ / 60; }
    int minute() const { return minutes_ % 60; }
private:
    int minutes_;
};

template <>
struct std::formatter<Time> : std::formatter<std::string> {
    auto format(const Time& t, std::format_context& ctx) const {
        return std::formatter<std::string>::format(std::format("{:02}:{:02}", t.hour(), t.minute()), ctx);
    }
};

int main() {
    Time t(23, 58);
    Time before = t++;
    std::cout << std::format("postfix returned {}, now {}\n", before, t);
    ++t;
    std::cout << std::format("after prefix {}\n", t);
    t += 125;
    std::cout << std::format("plus 125 minutes {:>8}|\n", t);
}
```

## Practice

1. Add `operator<<` and `operator>>` to a `Fraction` class.
2. Make a `Matrix` class with `operator()(row, col)`.
3. Write a functor `Threshold` that returns true for values above a limit and use it with `std::count_if`.
4. Why should `operator bool` usually be `explicit`?

---

[⬅ Day 052](../Day-052-Operator-Overloading-I-Arithmetic-Comparison-and-the-Spaceship-Operator/README.md) · [🏠 Home](../README.md) · [Day 054 ➡](../Day-054-Copy-Semantics-Copy-Constructor-Copy-Assignment-and-the-Rule-of-Three/README.md)
