# Day 069 · CRTP, Static Polymorphism and Policy-Based Design

_Templates and Generic Programming_

## CRTP: the Curiously Recurring Template Pattern
```cpp
template <typename Derived>
struct Shape { double area() const { return static_cast<const Derived&>(*this).areaImpl(); } };
struct Circle : Shape<Circle> { double areaImpl() const { ... } };
```
The base knows the derived type at compile time → calls are resolved statically (no vtable, can be inlined). Used for mixins (add `operator!=` from `operator==`, counters, cloning), and in libraries like Eigen.

## Static vs dynamic polymorphism
| | virtual functions | templates / CRTP / concepts |
|--|-------------------|------------------------------|
| decided | at run time | at compile time |
| heterogeneous containers | yes (`vector<unique_ptr<Base>>`) | no (or `std::variant`) |
| cost | indirect call | none, inlinable |
| code size | small | one copy per type |

## Policy-based design
Pass behaviour as template parameters: `Logger<ConsoleSink, TimestampFormat>` — configuration chosen at compile time.

## Examples

### Example 1: CRTP for static polymorphism  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <numbers>

template <typename Derived>
class Shape {
public:
    double area() const { return self().areaImpl(); }
    double perimeter() const { return self().perimeterImpl(); }
    void describe() const { std::cout << Derived::name() << ": area " << area() << ", perimeter " << perimeter() << '\n'; }
private:
    const Derived& self() const { return static_cast<const Derived&>(*this); }
};

class Circle : public Shape<Circle> {
public:
    explicit Circle(double r) : r_(r) {}
    double areaImpl() const { return std::numbers::pi * r_ * r_; }
    double perimeterImpl() const { return 2 * std::numbers::pi * r_; }
    static const char* name() { return "circle"; }
private:
    double r_;
};

class Rect : public Shape<Rect> {
public:
    Rect(double w, double h) : w_(w), h_(h) {}
    double areaImpl() const { return w_ * h_; }
    double perimeterImpl() const { return 2 * (w_ + h_); }
    static const char* name() { return "rectangle"; }
private:
    double w_, h_;
};

template <typename S>
double paintNeeded(const Shape<S>& s, double litresPerM2) { return s.area() * litresPerM2; }    // resolved at compile time

int main() {
    Circle c(1.5);
    Rect r(3, 4);
    c.describe();
    r.describe();
    std::cout << "paint: " << paintNeeded(c, 0.12) << " L and " << paintNeeded(r, 0.12) << " L\n";
}
```

### Example 2: CRTP mixins: comparison operators and an instance counter  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <string>

template <typename D>
struct Comparable {                                        // give < and == , get the rest
    friend bool operator>(const D& a, const D& b) { return b < a; }
    friend bool operator<=(const D& a, const D& b) { return !(b < a); }
    friend bool operator>=(const D& a, const D& b) { return !(a < b); }
    friend bool operator!=(const D& a, const D& b) { return !(a == b); }
};

template <typename D>
struct Counted {                                            // separate counter for every derived class
    Counted() { ++count; }
    Counted(const Counted&) { ++count; }
    ~Counted() { --count; }
    inline static int count = 0;
};

struct Rating : Comparable<Rating>, Counted<Rating> {
    int kva;
    explicit Rating(int k) : kva(k) {}
    friend bool operator<(const Rating& a, const Rating& b) { return a.kva < b.kva; }
    friend bool operator==(const Rating& a, const Rating& b) { return a.kva == b.kva; }
};

struct Label : Counted<Label> { std::string text; };

int main() {
    Rating a(100), b(250), c(250);
    std::cout << std::boolalpha << (a < b) << ' ' << (b > a) << ' ' << (b >= c) << ' ' << (a != c) << '\n';
    Label l1, l2;
    std::cout << "Ratings alive " << Counted<Rating>::count << ", Labels alive " << Counted<Label>::count << '\n';
}
```

### Example 3: Policy-based design: a logger configured with template parameters  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <chrono>
#include <iostream>
#include <sstream>
#include <string>

struct ConsoleSink { void write(const std::string& s) { std::cout << s << '\n'; } };
struct MemorySink { std::ostringstream buffer; void write(const std::string& s) { buffer << s << ';'; } };

struct NoPrefix { static std::string prefix(int) { return ""; } };
struct LevelPrefix { static std::string prefix(int level) { return level >= 2 ? "[ERROR] " : level == 1 ? "[WARN]  " : "[INFO]  "; } };

template <typename Sink, typename Prefix = LevelPrefix, int MinLevel = 0>
class Logger {
public:
    void log(int level, const std::string& msg) {
        if (level < MinLevel) return;                             // filtered out at compile-time cost of nothing
        sink_.write(Prefix::prefix(level) + msg);
        ++written_;
    }
    Sink& sink() { return sink_; }
    int written() const { return written_; }
private:
    Sink sink_;
    int written_ = 0;
};

int main() {
    Logger<ConsoleSink> console;
    console.log(0, "controller started");
    console.log(2, "inverter fault E-42");
    Logger<MemorySink, NoPrefix, 1> quiet;                           // only warnings and errors, kept in memory
    quiet.log(0, "ignored");
    quiet.log(1, "battery at 18%");
    quiet.log(2, "grid lost");
    std::cout << "memory sink: " << quiet.sink().buffer.str() << " (" << quiet.written() << " written)\n";
}
```

## Practice

1. Add a `volume()` to a CRTP `Solid<D>` base for cubes and spheres.
2. Write a CRTP `Printable<D>` mixin that adds `operator<<` using a `D::toString()`.
3. Compare the speed of a virtual call and a CRTP call in a loop of 100 million iterations at `-O2`.
4. Add a `FileSink` policy to the logger.

---

[⬅ Day 068](../Day-068-Type-Traits-if-constexpr-decltype-and-SFINAE/README.md) · [🏠 Home](../README.md) · [Day 070 ➡](../Day-070-STL-Overview-and-Iterators/README.md)
