# Day 057 · Virtual Functions and Runtime Polymorphism

_Object-Oriented Programming_

## Dynamic dispatch
```cpp
class Shape { public: virtual double area() const = 0; virtual ~Shape() = default; };
class Circle : public Shape { public: double area() const override { ... } };
std::unique_ptr<Shape> s = std::make_unique<Circle>(2);
s->area();     // calls Circle::area at run time
```
- Only works through **pointers or references** to the base.
- `override` — the compiler checks you really override (always use it).
- `final` — no further overriding / no derived classes.
- **Virtual destructor** in every polymorphic base: deleting a derived object through a base pointer without it is undefined behaviour.

## How it works: the vtable
Each polymorphic class has a table of function pointers; each object stores a hidden pointer (vptr) to its class's table. A virtual call = one indirection.

## Don't call virtual functions from constructors/destructors
During base construction the object is still a base: the derived override is not called.

## Examples

### Example 1: Polymorphic loads: one loop, many behaviours  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <cmath>
#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Load {
public:
    Load(std::string name, double kw) : name_(std::move(name)), kw_(kw) {}
    virtual ~Load() = default;
    virtual double powerAt(double hour) const { (void)hour; return kw_; }
    virtual std::string kind() const { return "constant"; }
    const std::string& name() const { return name_; }
protected:
    std::string name_;
    double kw_;
};

class Lighting : public Load {
public:
    using Load::Load;
    double powerAt(double h) const override { return h >= 18 || h < 6 ? kw_ : 0.1 * kw_; }
    std::string kind() const override { return "lighting"; }
};

class MotorLoad : public Load {
public:
    using Load::Load;
    double powerAt(double h) const override { return h >= 9 && h < 17 ? kw_ / 0.88 : 0; }
    std::string kind() const override { return "motor"; }
};

class Rooftop final : public Load {
public:
    using Load::Load;
    double powerAt(double h) const override { return h >= 7 && h <= 17 ? -kw_ * std::sin(3.14159265 * (h - 7) / 10) : 0; }
    std::string kind() const override { return "solar"; }
};

int main() {
    std::vector<std::unique_ptr<Load>> loads;
    loads.push_back(std::make_unique<Load>("Server room", 4));
    loads.push_back(std::make_unique<Lighting>("Street lights", 6));
    loads.push_back(std::make_unique<MotorLoad>("Workshop", 7.5));
    loads.push_back(std::make_unique<Rooftop>("Rooftop PV", 10));
    for (int hour : {3, 12, 20}) {
        double net = 0;
        std::cout << std::format("{:02}:00 ", hour);
        for (const auto& l : loads) { double p = l->powerAt(hour); net += p; std::cout << std::format("{}({})={:.1f} ", l->name(), l->kind(), p); }
        std::cout << std::format("| net {:.2f} kW\n", net);
    }
}
```

### Example 2: Why the base destructor must be virtual  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <memory>

struct NoVirtualBase { ~NoVirtualBase() { std::cout << "  ~NoVirtualBase\n"; } };
struct LeakyDerived : NoVirtualBase { ~LeakyDerived() { std::cout << "  ~LeakyDerived (only with a virtual base destructor)\n"; } };

struct GoodBase { virtual ~GoodBase() { std::cout << "  ~GoodBase\n"; } };
struct GoodDerived : GoodBase { ~GoodDerived() override { std::cout << "  ~GoodDerived\n"; } };

int main() {
    std::cout << "deleting through a base pointer with a virtual destructor:\n";
    std::unique_ptr<GoodBase> g = std::make_unique<GoodDerived>();
    g.reset();
    std::cout << "deleting the derived object directly (always fine):\n";
    { LeakyDerived d; }
    // std::unique_ptr<NoVirtualBase> b = std::make_unique<LeakyDerived>();   deleting it is undefined behaviour:
    //                                                                          ~LeakyDerived would be skipped
    std::cout << "rule: a class with virtual functions needs a virtual destructor\n";
}
```

### Example 3: The vtable cost, override/final checks and virtual calls in constructors  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>

struct Plain { double x; };
struct Poly { virtual ~Poly() = default; virtual void f() {} double x; };

struct Base {
    Base() { std::cout << "  Base constructor calls name(): " << name() << '\n'; }
    virtual ~Base() = default;
    virtual const char* name() const { return "Base"; }
};

struct Derived : Base {
    Derived() { std::cout << "  Derived constructor calls name(): " << name() << '\n'; }
    const char* name() const override { return "Derived"; }
    // const char* nmae() const override { return "x"; }   error: marked override but does not override
};

int main() {
    std::cout << "sizeof(Plain) = " << sizeof(Plain) << ", sizeof(Poly) = " << sizeof(Poly) << " (extra hidden vtable pointer)\n";
    Derived d;
    const Base& b = d;
    std::cout << "  after construction, through a Base&: " << b.name() << '\n';
}
```

## Practice

1. Create `Payment` with `UpiPayment`, `CardPayment` and `CashPayment` and process a vector of them.
2. Remove `virtual` from the base function and see which version runs.
3. Mark a class `final` and try to derive from it.
4. Explain the vtable in three sentences.

---

[⬅ Day 056](../Day-056-Inheritance-Base-and-Derived-Classes/README.md) · [🏠 Home](../README.md) · [Day 058 ➡](../Day-058-Abstract-Classes-Interfaces-and-Object-Slicing/README.md)
