# Day 047 · Classes and Objects: struct vs class, Members and Access

_Object-Oriented Programming_

## A class bundles data and behaviour
```cpp
class Transformer {
public:                                  // the interface
    void addLoad(double kva);
    double loadPercent() const;
private:                                 // the implementation details
    double ratingKva_ = 100;
    double loadKva_ = 0;
};
```
- `struct` and `class` are the same except the **default access**: `struct` members are public, `class` members are private. Convention: `struct` for plain data, `class` when there are invariants to protect.
- Access specifiers: `public`, `private`, `protected` (for derived classes).
- Member functions can be defined inside the class (implicitly inline) or outside with `Transformer::addLoad`.
- Objects can live on the stack (`Transformer t;`), on the heap (`std::make_unique<Transformer>()`), or inside containers.

## The four pillars
Encapsulation · Abstraction · Inheritance · Polymorphism.

## Examples

### Example 1: A first class with private data and public methods  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <format>
#include <iostream>
#include <string>

class Transformer {
public:
    void setup(std::string id, double ratingKva) { id_ = std::move(id); ratingKva_ = ratingKva; }
    void addLoad(double kva) { if (kva > 0) loadKva_ += kva; }
    double loadPercent() const { return 100 * loadKva_ / ratingKva_; }
    bool overloaded() const { return loadKva_ > ratingKva_; }
    std::string describe() const;

private:
    std::string id_ = "unnamed";
    double ratingKva_ = 100;
    double loadKva_ = 0;
};

std::string Transformer::describe() const {                  // defined outside the class
    return std::format("{}: {:.0f}/{:.0f} kVA ({:.1f}%){}", id_, loadKva_, ratingKva_, loadPercent(), overloaded() ? " OVERLOADED" : "");
}

int main() {
    Transformer t1, t2;
    t1.setup("TR-01", 250);
    t1.addLoad(180);
    t2.setup("TR-02", 100);
    t2.addLoad(60);
    t2.addLoad(55);
    t2.addLoad(-500);                                          // rejected by the class
    std::cout << t1.describe() << '\n' << t2.describe() << '\n';
    // t1.loadKva_ = 1e9;   error: 'double Transformer::loadKva_' is private
}
```

### Example 2: struct for plain data, class for invariants  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct Reading {                    // plain data: public members, no invariants
    std::string meter;
    double kwh;
};

class Battery {                     // invariant: 0 <= charge <= capacity
public:
    explicit Battery(double capacityKwh) : capacity_(capacityKwh) {
        if (capacityKwh <= 0) throw std::invalid_argument("capacity must be positive");
    }
    double charge(double kwh) { double accepted = std::min(kwh, capacity_ - stored_); stored_ += accepted; return accepted; }
    double discharge(double kwh) { double given = std::min(kwh, stored_); stored_ -= given; return given; }
    double soc() const { return 100 * stored_ / capacity_; }
private:
    double capacity_;
    double stored_ = 0;
};

int main() {
    std::vector<Reading> rs{{"EM-1", 12.5}, {"EM-2", 9.75}};
    for (const auto& r : rs) std::cout << r.meter << ' ' << r.kwh << '\n';
    Battery b(10);
    std::cout << "accepted " << b.charge(14) << " kWh, SoC " << b.soc() << "%\n";
    std::cout << "gave " << b.discharge(3.5) << " kWh, SoC " << b.soc() << "%\n";
    try { Battery bad(-1); } catch (const std::invalid_argument& e) { std::cout << "error: " << e.what() << '\n'; }
}
```

### Example 3: Objects on the stack, on the heap and in containers  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Motor {
public:
    void set(std::string name, double kw) { name_ = std::move(name); kw_ = kw; }
    double inputKw(double efficiency) const { return kw_ / efficiency; }
    const std::string& name() const { return name_; }
private:
    std::string name_;
    double kw_ = 0;
};

int main() {
    Motor m;                                        // stack
    m.set("pump", 7.5);
    auto h = std::make_unique<Motor>();             // heap, owned by a smart pointer
    h->set("compressor", 15);
    std::vector<Motor> plant(3);                    // three default motors in a container
    plant[0].set("fan-1", 2.2); plant[1].set("fan-2", 2.2); plant[2].set("conveyor", 5.5);
    double total = m.inputKw(0.9) + h->inputKw(0.92);
    for (const auto& x : plant) total += x.inputKw(0.88);
    std::cout << "objects: " << m.name() << ", " << h->name() << ", " << plant.size() << " in a vector; total input " << total << " kW\n";
    std::cout << "sizeof(Motor) = " << sizeof(Motor) << " bytes (only the data members, functions are shared)\n";
}
```

## Practice

1. Write a `BankAccount` class with deposit, withdraw (no overdraft) and balance.
2. Write a `Rectangle` class with area, perimeter and isSquare.
3. Convert a plain struct of your choice into a class with an invariant.
4. Why do member functions not increase `sizeof` of an object?

---

[⬅ Day 046](../Day-046-Memory-Layout-Alignment-and-Debugging-Memory-Errors/README.md) · [🏠 Home](../README.md) · [Day 048 ➡](../Day-048-Constructors-Default-Parameterized-Initializer-Lists-Delegating-and-explicit/README.md)
