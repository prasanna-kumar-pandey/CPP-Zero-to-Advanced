# Day 059 · Multiple Inheritance, the Diamond and Virtual Inheritance

_Object-Oriented Programming_

## Multiple inheritance
`class SmartMeter : public Meter, public NetworkDevice { ... };` — common and safe when the bases are **interfaces**.

## The diamond problem
```
        Device
       /      \
   Meter    NetworkDevice
       \      /
      SmartMeter        -> two copies of Device!
```
With normal inheritance `SmartMeter` contains **two** `Device` subobjects (ambiguous `id`). **Virtual inheritance** (`class Meter : virtual public Device`) shares one; the **most derived class** then constructs the virtual base.

## Ambiguity
If two bases have the same member name, qualify it: `Meter::reset()`.

Guideline: multiple inheritance of interfaces is fine; of stateful classes, think twice.

## Examples

### Example 1: The diamond without and with virtual inheritance  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <string>

namespace plain {
struct Device { std::string id = "dev"; };
struct Meter : Device {};
struct NetworkDevice : Device {};
struct SmartMeter : Meter, NetworkDevice {};
}

namespace fixed {
struct Device {
    std::string id;
    explicit Device(std::string i) : id(std::move(i)) { std::cout << "  Device(" << id << ") constructed once\n"; }
};
struct Meter : virtual Device { Meter() : Device("never used") {} double kwh = 0; };
struct NetworkDevice : virtual Device { NetworkDevice() : Device("never used") {} std::string ip = "10.0.0.7"; };
struct SmartMeter : Meter, NetworkDevice { SmartMeter() : Device("SM-42") {} };    // the most derived class builds the virtual base
}

int main() {
    plain::SmartMeter a;
    a.Meter::id = "as meter";
    a.NetworkDevice::id = "as network device";                 // two separate copies
    std::cout << "plain: sizeof " << sizeof(a) << ", ids: " << a.Meter::id << " / " << a.NetworkDevice::id << '\n';
    // std::cout << a.id;   error: request for member 'id' is ambiguous
    fixed::SmartMeter b;
    std::cout << "virtual: one id = " << b.id << ", ip " << b.ip << '\n';
}
```

### Example 2: Multiple interfaces: the common, safe use  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <string>

struct Printable { virtual ~Printable() = default; virtual std::string print() const = 0; };
struct Serializable { virtual ~Serializable() = default; virtual std::string toCsv() const = 0; };
struct Validatable { virtual ~Validatable() = default; virtual bool valid() const = 0; };

class Reading : public Printable, public Serializable, public Validatable {
public:
    Reading(std::string meter, double v) : meter_(std::move(meter)), volts_(v) {}
    std::string print() const override { return meter_ + ": " + std::to_string(volts_) + " V"; }
    std::string toCsv() const override { return meter_ + "," + std::to_string(volts_); }
    bool valid() const override { return volts_ > 100 && volts_ < 300; }
private:
    std::string meter_;
    double volts_;
};

void show(const Printable& p) { std::cout << p.print() << '\n'; }
void save(const Serializable& s) { std::cout << "csv: " << s.toCsv() << '\n'; }

int main() {
    Reading r("EM-9", 231.5), bad("EM-10", 512);
    show(r); save(r);
    for (const Validatable* v : {static_cast<const Validatable*>(&r), static_cast<const Validatable*>(&bad)}) std::cout << "valid: " << v->valid() << '\n';
}
```

### Example 3: Resolving name clashes between two bases  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>

struct Display { void reset() { std::cout << "  display cleared\n"; } int brightness = 70; };
struct Counter { void reset() { std::cout << "  counter zeroed\n"; } int count = 12; };

struct EnergyMeter : Display, Counter {
    void reset() {                         // one function that decides what reset means
        Display::reset();
        Counter::reset();
    }
};

int main() {
    EnergyMeter m;
    m.Display::reset();                    // qualify to pick one base
    std::cout << "brightness " << m.brightness << ", count " << m.count << '\n';
    m.reset();
}
```

## Practice

1. Build a diamond and print the addresses of the base subobjects with and without virtual inheritance.
2. Make a class implement `Drawable` and `Clickable` interfaces.
3. Resolve an ambiguous member call with qualification.
4. Why must the most derived class construct a virtual base?

---

[⬅ Day 058](../Day-058-Abstract-Classes-Interfaces-and-Object-Slicing/README.md) · [🏠 Home](../README.md) · [Day 060 ➡](../Day-060-RTTI-dynamic-cast-and-typeid-and-Alternatives-with-std-variant/README.md)
