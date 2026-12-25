# Day 056 · Inheritance: Base and Derived Classes

_Object-Oriented Programming_

## IS-A relationships
```cpp
class Vehicle { ... };
class Car : public Vehicle { ... };     // a Car IS-A Vehicle
```
| Inheritance | public members of Base become | protected members become |
|-------------|------------------------------|--------------------------|
| `public` (normal) | public | protected |
| `protected` | protected | protected |
| `private` | private | private |
Private members are inherited but not accessible in the derived class.

## Construction order
Base constructor → member constructors → derived constructor body. Destruction is the reverse. Call a specific base constructor in the initializer list: `Car(...) : Vehicle(name) {}`. Inherit base constructors with `using Vehicle::Vehicle;`.

## Name hiding
A derived function with the same name **hides all** base overloads; bring them back with `using Base::f;`.

## Prefer composition for HAS-A
Inheritance couples classes tightly; use it for real IS-A relationships and polymorphism.

## Examples

### Example 1: A three-level hierarchy with base initialization  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <format>
#include <iostream>
#include <string>

class Employee {                                             // members are initialized in declaration order
public:
    Employee(std::string name, double basic) : basic_(basic), name_(std::move(name)) { std::cout << "  Employee(" << name_ << ")\n"; }
    double salary() const { return basic_ * 1.4; }          // basic + 40% DA
    const std::string& name() const { return name_; }
protected:
    double basic_;                                           // visible to derived classes
private:
    std::string name_;
};

class Engineer : public Employee {
public:
    Engineer(std::string name, double basic, double site) : Employee(std::move(name), basic), site_(site) { std::cout << "  Engineer\n"; }
    double salary() const { return Employee::salary() + site_; }   // reuse the base version
protected:
    double site_;
};

class ChiefEngineer : public Engineer {
public:
    ChiefEngineer(std::string name, double basic, double site, int team) : Engineer(std::move(name), basic, site), team_(team) { std::cout << "  ChiefEngineer\n"; }
    double salary() const { return Engineer::salary() + 1500.0 * team_ + 0.05 * basic_; }
private:
    int team_;
};

int main() {
    Employee e("Omkar", 30000);
    Engineer g("Pallavi", 45000, 8000);
    ChiefEngineer c("Raghav", 70000, 12000, 6);
    std::cout << std::format("{:<8} {:>10.2f}\n{:<8} {:>10.2f}\n{:<8} {:>10.2f}\n", e.name(), e.salary(), g.name(), g.salary(), c.name(), c.salary());
}
```

### Example 2: Construction and destruction order with inheritance and members  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>

struct Part { const char* n; explicit Part(const char* s) : n(s) { std::cout << "  + member " << n << '\n'; } ~Part() { std::cout << "  - member " << n << '\n'; } };

struct Base {
    Base() { std::cout << "  + Base\n"; }
    ~Base() { std::cout << "  - Base\n"; }
};

struct Derived : Base {
    Part a{"a"};
    Part b{"b"};
    Derived() { std::cout << "  + Derived body\n"; }
    ~Derived() { std::cout << "  - Derived body\n"; }
};

int main() {
    std::cout << "creating:\n";
    {
        Derived d;
        std::cout << "destroying:\n";
    }
}
```

### Example 3: Inheriting constructors and un-hiding base overloads  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <string>

class Logger {
public:
    explicit Logger(std::string prefix) : prefix_(std::move(prefix)) {}
    void log(const std::string& msg) const { std::cout << prefix_ << msg << '\n'; }
    void log(int code) const { std::cout << prefix_ << "code " << code << '\n'; }
protected:
    std::string prefix_;
};

class AlarmLogger : public Logger {
public:
    using Logger::Logger;                        // inherit Logger(std::string)
    using Logger::log;                           // without this, log(int) and log(string) would be hidden
    void log(double value) const { std::cout << prefix_ << "ALARM value " << value << '\n'; }
};

int main() {
    AlarmLogger a("[scada] ");
    a.log("breaker CB-3 opened");
    a.log(42);
    a.log(262.5);
}
```

## Practice

1. Build `Vehicle → Car → ElectricCar` with a `range()` that reuses the base version.
2. Show the construction order of a class with a base and two members.
3. Demonstrate name hiding, then fix it with `using`.
4. When is private inheritance useful?

---

[⬅ Day 055](../Day-055-Move-Semantics-rvalue-References-std-move-and-the-Rules-of-Five-and-Zero/README.md) · [🏠 Home](../README.md) · [Day 057 ➡](../Day-057-Virtual-Functions-and-Runtime-Polymorphism/README.md)
