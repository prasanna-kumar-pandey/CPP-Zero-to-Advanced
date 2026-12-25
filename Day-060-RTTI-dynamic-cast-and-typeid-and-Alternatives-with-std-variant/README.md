# Day 060 · RTTI: dynamic_cast and typeid, and Alternatives with std::variant

_Object-Oriented Programming_

## Run-Time Type Information
- `dynamic_cast<Derived*>(basePtr)` — returns `nullptr` if the object isn't a `Derived` (references throw `std::bad_cast`). Requires a polymorphic base.
- `typeid(*basePtr).name()` — the dynamic type (implementation-specific name).
- Frequent `dynamic_cast` often signals a missing virtual function in the design.

## Closed sets of types: std::variant + std::visit (C++17)
When you know all the alternatives, `std::variant<Circle, Square, Triangle>` holds exactly one of them **by value** (no heap, no virtual). `std::visit` with an "overloaded" lambda set handles each type; adding a type makes missing cases a compile error.

## Examples

### Example 1: dynamic_cast for safe downcasting  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <memory>
#include <string>
#include <typeinfo>
#include <vector>

struct Device { virtual ~Device() = default; virtual std::string name() const = 0; };
struct Inverter : Device { std::string name() const override { return "inverter"; } double efficiency = 0.97; };
struct Battery : Device { std::string name() const override { return "battery"; } double soc = 64; void balance() { std::cout << "    balancing cells\n"; } };

int main() {
    std::vector<std::unique_ptr<Device>> site;
    site.push_back(std::make_unique<Inverter>());
    site.push_back(std::make_unique<Battery>());
    site.push_back(std::make_unique<Inverter>());
    for (const auto& d : site) {
        std::cout << d->name() << " (typeid name " << typeid(*d).name() << ")\n";
        if (auto* b = dynamic_cast<Battery*>(d.get())) {
            std::cout << "    battery SoC " << b->soc << "%\n";
            b->balance();
        } else if (auto* inv = dynamic_cast<Inverter*>(d.get())) {
            std::cout << "    efficiency " << inv->efficiency << '\n';
        }
    }
    try {
        Device& ref = *site[0];
        (void)dynamic_cast<Battery&>(ref);                 // reference version throws on failure
    } catch (const std::bad_cast&) {
        std::cout << "bad_cast: the first device is not a battery\n";
    }
}
```

### Example 2: std::variant and std::visit: polymorphism without inheritance  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <cmath>
#include <iostream>
#include <string>
#include <variant>
#include <vector>

struct Circle { double r; };
struct Rect { double w, h; };
struct Triangle { double a, b, c; };
using Shape = std::variant<Circle, Rect, Triangle>;

template <typename... Fs> struct overloaded : Fs... { using Fs::operator()...; };   // lambda overload set

double area(const Shape& s) {
    return std::visit(overloaded{
        [](const Circle& c) { return 3.14159265 * c.r * c.r; },
        [](const Rect& r) { return r.w * r.h; },
        [](const Triangle& t) { double p = (t.a + t.b + t.c) / 2; return std::sqrt(p * (p - t.a) * (p - t.b) * (p - t.c)); },
    }, s);
}

int main() {
    std::vector<Shape> shapes{Circle{1}, Rect{2, 3}, Triangle{3, 4, 5}};
    for (const auto& s : shapes) std::cout << "index " << s.index() << " area " << area(s) << '\n';
    Shape s = Rect{1, 1};
    if (std::holds_alternative<Rect>(s)) std::cout << "it holds a Rect of width " << std::get<Rect>(s).w << '\n';
    if (auto* c = std::get_if<Circle>(&s); !c) std::cout << "get_if<Circle> returned nullptr\n";
    std::cout << "sizeof(Shape) = " << sizeof(Shape) << " (no heap allocation)\n";
}
```

### Example 3: Event handling: virtual dispatch vs variant visitation  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <type_traits>
#include <memory>
#include <string>
#include <variant>
#include <vector>

struct Event { virtual ~Event() = default; virtual void handle() const = 0; };
struct Trip : Event { std::string breaker; explicit Trip(std::string b) : breaker(std::move(b)) {} void handle() const override { std::cout << "  [virtual] trip of " << breaker << '\n'; } };
struct Alarm : Event { int code; explicit Alarm(int c) : code(c) {} void handle() const override { std::cout << "  [virtual] alarm " << code << '\n'; } };

struct TripV { std::string breaker; };
struct AlarmV { int code; };
using EventV = std::variant<TripV, AlarmV>;

int main() {
    std::vector<std::unique_ptr<Event>> open;                      // open set: new event classes can be added anywhere
    open.push_back(std::make_unique<Trip>("CB-7"));
    open.push_back(std::make_unique<Alarm>(301));
    for (const auto& e : open) e->handle();

    std::vector<EventV> closed{TripV{"CB-9"}, AlarmV{415}};        // closed set: all types known, stored by value
    for (const auto& e : closed)
        std::visit([](const auto& ev) {
            using T = std::decay_t<decltype(ev)>;
            if constexpr (std::is_same_v<T, TripV>) std::cout << "  [variant] trip of " << ev.breaker << '\n';
            else std::cout << "  [variant] alarm " << ev.code << '\n';
        }, e);
}
```

## Practice

1. Count the objects of each derived type in a vector using `dynamic_cast`.
2. Rewrite a small class hierarchy using `std::variant`.
3. Add a new alternative to a variant and see the visitor fail to compile.
4. When is `dynamic_cast` a sign of bad design?

---

[⬅ Day 059](../Day-059-Multiple-Inheritance-the-Diamond-and-Virtual-Inheritance/README.md) · [🏠 Home](../README.md) · [Day 061 ➡](../Day-061-enum-class-Nested-Types-Composition-and-Aggregation/README.md)
