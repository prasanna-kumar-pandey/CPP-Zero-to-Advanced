# Day 050 · this, const Member Functions, mutable and Method Chaining

_Object-Oriented Programming_

## this
Inside a member function, `this` is a pointer to the current object. Uses: disambiguate names (`this->rate = rate;`), return `*this` for **method chaining**, pass the object to others.

## const member functions
`double area() const;` promises not to modify the object. Only const functions can be called on `const` objects or through `const&` — so mark every function that doesn't modify state as `const`.

## mutable
A `mutable` member can be changed in const functions: caches, counters, mutexes (logical constness).

## Overloading on const
`T& at(i)` and `const T& at(i) const` — the right one is chosen automatically.

## Deducing this (C++23)
`void f(this auto& self)` — not yet in every compiler.

## Examples

### Example 1: Method chaining by returning *this  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <format>
#include <iostream>
#include <string>

class Invoice {
public:
    Invoice& to(std::string customer) { customer_ = std::move(customer); return *this; }
    Invoice& add(const std::string& item, int qty, double rate) {
        lines_ += std::format("  {:<18} {:>3} x {:>8.2f} = {:>9.2f}\n", item, qty, rate, qty * rate);
        total_ += qty * rate;
        return *this;
    }
    Invoice& discount(double percent) {
        double d = total_ * percent / 100;
        lines_ += std::format("  {:<33} -{:>9.2f}\n", std::format("discount {}%", percent), d);
        total_ -= d;
        return *this;
    }
    void print() const { std::cout << "Invoice for " << customer_ << '\n' << lines_ << std::format("  {:<33} {:>10.2f}\n", "TOTAL", total_); }
private:
    std::string customer_ = "walk-in", lines_;
    double total_ = 0;
};

int main() {
    Invoice().to("Sharma Electricals").add("Solar panel 540W", 6, 13500).add("Inverter 5 kW", 1, 48000).add("DC cable (m)", 40, 95).discount(5).print();
}
```

### Example 2: const correctness and const overloading  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <stdexcept>
#include <vector>

class Readings {
public:
    void add(double v) { data_.push_back(v); }
    double& at(std::size_t i) { check(i); return data_[i]; }             // for non-const objects: modifiable
    const double& at(std::size_t i) const { check(i); return data_[i]; } // for const objects: read only
    double average() const { double s = 0; for (double v : data_) s += v; return data_.empty() ? 0 : s / static_cast<double>(data_.size()); }
    std::size_t size() const { return data_.size(); }
private:
    void check(std::size_t i) const { if (i >= data_.size()) throw std::out_of_range("bad index"); }
    std::vector<double> data_;
};

void report(const Readings& r) {                  // const reference: only const functions allowed
    std::cout << "average " << r.average() << ", first " << r.at(0) << '\n';
    // r.add(5);   error: add is not const
}

int main() {
    Readings r;
    r.add(229.5); r.add(231.0); r.add(230.4);
    r.at(0) = 230.0;                              // non-const at
    report(r);
}
```

### Example 3: mutable: caching an expensive result in a const function  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <cmath>
#include <iostream>
#include <vector>

class Signal {
public:
    explicit Signal(std::vector<double> samples) : samples_(std::move(samples)) {}
    double rms() const {
        if (!cached_) {
            ++computations_;
            double s = 0;
            for (double v : samples_) s += v * v;
            rms_ = std::sqrt(s / static_cast<double>(samples_.size()));
            cached_ = true;
        }
        return rms_;
    }
    int computations() const { return computations_; }
private:
    std::vector<double> samples_;
    mutable double rms_ = 0;          // logical constness: the observable state doesn't change
    mutable bool cached_ = false;
    mutable int computations_ = 0;
};

int main() {
    std::vector<double> s;
    for (int k = 0; k < 1000; ++k) s.push_back(325 * std::sin(2 * 3.14159265358979 * 50 * k / 10000.0));
    const Signal sig(s);
    for (int i = 0; i < 5; ++i) std::cout << sig.rms() << ' ';
    std::cout << "\ncomputed only " << sig.computations() << " time(s)\n";
}
```

## Practice

1. Make every possible member function of an old class `const`.
2. Write a `QueryBuilder` with chaining: `select("*").from("meters").where("kwh > 100")`.
3. Add a mutable access counter to a class with const getters.
4. Why can't a const member function call a non-const one?

---

[⬅ Day 049](../Day-049-Destructors-Object-Lifetime-and-RAII-Classes/README.md) · [🏠 Home](../README.md) · [Day 051 ➡](../Day-051-static-Members-Friends-and-Singletons/README.md)
