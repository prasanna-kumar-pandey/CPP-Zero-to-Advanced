# Day 109 · C++ Idioms: pImpl, Type Erasure, Scope Guards and NVI

_Advanced C++ and Tooling_

| Idiom | Idea | Benefit |
|-------|------|---------|
| **RAII** | resources owned by objects | no leaks, exception safety |
| **pImpl** (pointer to implementation) | the header holds only `std::unique_ptr<Impl>` | private details hidden, faster rebuilds, stable ABI |
| **Type erasure** | a non-template wrapper around any type with the right interface (`std::function`, `std::any`) | value semantics + polymorphism without inheritance |
| **Scope guard** | run a lambda when the scope ends | ad-hoc cleanup / rollback |
| **NVI** (non-virtual interface) | public non-virtual function calls private virtual hooks | base enforces pre/post conditions |
| **CRTP**, **copy-and-swap**, **rule of zero**, **SFINAE/concepts** | covered earlier | |
| **Passkey**, **erase-remove**, **attorney-client** | finer access control / algorithms | |

## Examples

### pImpl: the public header  ([`inverter.h`](inverter.h))

```cpp
#pragma once
#include <memory>
#include <string>

class Inverter {
public:
    explicit Inverter(std::string model);
    ~Inverter();                                   // defined in the .cpp where Impl is complete
    Inverter(Inverter&&) noexcept;
    Inverter& operator=(Inverter&&) noexcept;
    void setPower(double kw);
    std::string status() const;
private:
    struct Impl;                                   // only declared: users never see the details
    std::unique_ptr<Impl> impl_;
};
```

### pImpl: the hidden implementation  ([`inverter.cpp`](inverter.cpp))

```cpp
#include "inverter.h"

#include <algorithm>
#include <sstream>
#include <vector>

struct Inverter::Impl {                            // can change freely without recompiling users of inverter.h
    std::string model;
    double ratedKw = 5.0;
    double powerKw = 0;
    std::vector<double> history;
};

Inverter::Inverter(std::string model) : impl_(std::make_unique<Impl>()) { impl_->model = std::move(model); }
Inverter::~Inverter() = default;
Inverter::Inverter(Inverter&&) noexcept = default;
Inverter& Inverter::operator=(Inverter&&) noexcept = default;

void Inverter::setPower(double kw) {
    impl_->powerKw = std::clamp(kw, 0.0, impl_->ratedKw);
    impl_->history.push_back(impl_->powerKw);
}

std::string Inverter::status() const {
    std::ostringstream os;
    os << impl_->model << ": " << impl_->powerKw << " / " << impl_->ratedKw << " kW, " << impl_->history.size() << " set-points";
    return os.str();
}
```

### pImpl: using the class  ([`main.cpp`](main.cpp))

```cpp
// Compile: g++ main.cpp inverter.cpp -o inverter
#include <iostream>

#include "inverter.h"

int main() {
    Inverter inv("SunVolt-5K");
    inv.setPower(3.2);
    inv.setPower(7.0);                             // clamped to the rating
    std::cout << inv.status() << '\n';
    Inverter moved = std::move(inv);
    std::cout << "after move: " << moved.status() << '\n';
}
```

### Example 1: Type erasure: a Drawable wrapper for unrelated types, and a scope guard  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

class Drawable {                                       // holds ANY type that has draw() const
public:
    template <typename T>
    Drawable(T obj) : self_(std::make_unique<Model<T>>(std::move(obj))) {}
    Drawable(const Drawable& o) : self_(o.self_->clone()) {}
    Drawable& operator=(Drawable o) { std::swap(self_, o.self_); return *this; }
    Drawable(Drawable&&) noexcept = default;
    void draw() const { self_->draw(); }
private:
    struct Concept { virtual ~Concept() = default; virtual void draw() const = 0; virtual std::unique_ptr<Concept> clone() const = 0; };
    template <typename T>
    struct Model : Concept {
        explicit Model(T o) : obj(std::move(o)) {}
        void draw() const override { obj.draw(); }
        std::unique_ptr<Concept> clone() const override { return std::make_unique<Model>(*this); }
        T obj;
    };
    std::unique_ptr<Concept> self_;
};

struct Resistor { double ohms; void draw() const { std::cout << "-[" << ohms << " ohm]-\n"; } };
struct Switch { bool closed; void draw() const { std::cout << (closed ? "-o--o-  (closed)\n" : "-o  o-  (open)\n"); } };

template <typename F>
class ScopeGuard {
public:
    explicit ScopeGuard(F f) : f_(std::move(f)) {}
    ~ScopeGuard() { if (active_) f_(); }
    void dismiss() { active_ = false; }
    ScopeGuard(const ScopeGuard&) = delete;
    ScopeGuard& operator=(const ScopeGuard&) = delete;
private:
    F f_;
    bool active_ = true;
};

int main() {
    std::vector<Drawable> circuit{Resistor{220}, Switch{false}, Resistor{1000}};   // no common base class needed
    circuit.push_back(Switch{true});
    for (const auto& part : circuit) part.draw();
    std::vector<std::string> log;
    {
        log.push_back("start transaction");
        ScopeGuard rollback([&] { log.push_back("rolled back"); });
        log.push_back("step 1 ok");
        bool step2ok = false;
        if (step2ok) rollback.dismiss();                  // only commit when everything worked
    }
    for (const auto& l : log) std::cout << l << '\n';
}
```

### Example 2: NVI: the base class controls the algorithm, derived classes fill in steps  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class Protection {
public:
    virtual ~Protection() = default;
    bool check(double amps) {                         // public, NOT virtual: always validates and logs
        if (amps < 0) throw std::invalid_argument("negative current");
        bool trip = shouldTrip(amps);
        std::cout << name() << " at " << amps << " A -> " << (trip ? "TRIP" : "ok") << '\n';
        return trip;
    }
private:
    virtual bool shouldTrip(double amps) const = 0;   // private virtual hooks
    virtual std::string name() const = 0;
};

class Instantaneous : public Protection {
    bool shouldTrip(double a) const override { return a > 400; }
    std::string name() const override { return "instantaneous"; }
};

class Thermal : public Protection {
    mutable double heat_ = 0;
    bool shouldTrip(double a) const override { heat_ = heat_ * 0.5 + a * a / 10000; return heat_ > 8; }
    std::string name() const override { return "thermal"; }
};

int main() {
    std::vector<std::unique_ptr<Protection>> relays;
    relays.push_back(std::make_unique<Instantaneous>());
    relays.push_back(std::make_unique<Thermal>());
    for (double a : {120.0, 250.0, 260.0, 450.0})
        for (auto& r : relays) r->check(a);
}
```

## Practice

1. Convert a class with many private members into the pImpl idiom.
2. Write a type-erased `AnyShape` that stores circles and squares and computes `area()`.
3. Use a scope guard to restore `std::cout` formatting flags.
4. Explain why the pImpl destructor must be defined in the .cpp file.

---

[⬅ Day 108](../Day-108-Performance-Measuring-Cache-Friendly-Code-and-Avoiding-Copies/README.md) · [🏠 Home](../README.md) · [Day 110 ➡](../Day-110-Complexity-and-a-Generic-Linked-List-with-unique-ptr/README.md)
