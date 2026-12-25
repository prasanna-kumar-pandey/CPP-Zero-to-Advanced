# Day 058 · Abstract Classes, Interfaces and Object Slicing

_Object-Oriented Programming_

## Pure virtual functions
`virtual double area() const = 0;` makes the class **abstract**: it can't be instantiated, derived classes must implement the function.
An **interface** in C++ is an abstract class with only pure virtual functions (and a virtual destructor). A class can implement several interfaces through multiple inheritance.

## Template Method pattern
A non-virtual public function defines the algorithm; private/protected virtual "hooks" let derived classes customise steps (Non-Virtual Interface idiom).

## Object slicing
Copying a derived object into a base **value** cuts off the derived part: `Shape s = circle;` loses everything Circle-specific, and virtual calls go to Shape. Polymorphic objects must be handled through pointers/references; mark copy operations of polymorphic bases deleted or protected, and provide `clone()` if copies are needed.

## Examples

### Example 1: An abstract base with pure virtual functions  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class PowerPlant {
public:
    PowerPlant(std::string name, double mw) : name_(std::move(name)), mw_(mw) {}
    virtual ~PowerPlant() = default;
    virtual double capacityFactor() const = 0;          // pure virtual
    virtual double co2PerMwh() const = 0;
    double annualMwh() const { return mw_ * capacityFactor() * 8760; }    // shared code
    std::string summary() const {
        return std::format("{:<16} {:5.0f} MW  CF {:3.0f}%  {:>9.0f} MWh/yr  CO2 {:>9.0f} t", name_, mw_, 100 * capacityFactor(), annualMwh(), annualMwh() * co2PerMwh());
    }
protected:
    std::string name_;
    double mw_;
};

class Coal : public PowerPlant { public: using PowerPlant::PowerPlant; double capacityFactor() const override { return 0.62; } double co2PerMwh() const override { return 0.95; } };
class Solar : public PowerPlant { public: using PowerPlant::PowerPlant; double capacityFactor() const override { return 0.21; } double co2PerMwh() const override { return 0; } };
class Hydro : public PowerPlant {
public:
    Hydro(std::string n, double mw, bool goodMonsoon) : PowerPlant(std::move(n), mw), monsoon_(goodMonsoon) {}
    double capacityFactor() const override { return monsoon_ ? 0.48 : 0.36; }
    double co2PerMwh() const override { return 0.01; }
private:
    bool monsoon_;
};

int main() {
    std::vector<std::unique_ptr<PowerPlant>> fleet;
    fleet.push_back(std::make_unique<Coal>("Thermal Unit 5", 500));
    fleet.push_back(std::make_unique<Solar>("Desert Solar", 300));
    fleet.push_back(std::make_unique<Hydro>("Valley Hydro", 240, true));
    for (const auto& p : fleet) std::cout << p->summary() << '\n';
    // PowerPlant p("x", 1);   error: cannot declare an object of abstract type
}
```

### Example 2: Interfaces and implementing several of them  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Switchable {
public:
    virtual ~Switchable() = default;
    virtual void turnOn() = 0;
    virtual void turnOff() = 0;
    virtual bool isOn() const = 0;
};

class Metered {
public:
    virtual ~Metered() = default;
    virtual double energyKwh() const = 0;
    double cost(double tariff) const { return energyKwh() * tariff; }    // interfaces may have helpers
};

class SmartPlug : public Switchable, public Metered {
public:
    explicit SmartPlug(double watts) : watts_(watts) {}
    void turnOn() override { on_ = true; }
    void turnOff() override { on_ = false; }
    bool isOn() const override { return on_; }
    double energyKwh() const override { return kwh_; }
    void run(double hours) { if (on_) kwh_ += watts_ * hours / 1000; }
private:
    double watts_, kwh_ = 0;
    bool on_ = false;
};

void allOff(const std::vector<Switchable*>& devices) { for (auto* d : devices) d->turnOff(); }

int main() {
    SmartPlug heater(2000), tv(120);
    heater.turnOn(); tv.turnOn();
    heater.run(1.5); tv.run(4);
    allOff({&heater, &tv});
    heater.run(3);                                       // off: no energy
    const Metered& m = heater;
    std::cout << "heater " << m.energyKwh() << " kWh, cost Rs " << m.cost(7.5) << "; tv " << tv.energyKwh() << " kWh; on? " << heater.isOn() << '\n';
}
```

### Example 3: Object slicing and a virtual clone()  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <memory>
#include <vector>

class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const { return 0; }
    virtual std::unique_ptr<Shape> clone() const = 0;
protected:
    Shape() = default;
    Shape(const Shape&) = default;                     // protected: prevents slicing copies from outside
};

class Circle : public Shape {
public:
    explicit Circle(double r) : r_(r) {}
    double area() const override { return 3.14159265 * r_ * r_; }
    std::unique_ptr<Shape> clone() const override { return std::make_unique<Circle>(*this); }
private:
    double r_;
};

class Square : public Shape {
public:
    explicit Square(double s) : s_(s) {}
    double area() const override { return s_ * s_; }
    std::unique_ptr<Shape> clone() const override { return std::make_unique<Square>(*this); }
private:
    double s_;
};

int main() {
    Circle c(2);
    // Shape s = c;   error now: the copy constructor is protected, so the slicing bug can't happen
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(1));
    shapes.push_back(std::make_unique<Square>(3));
    std::vector<std::unique_ptr<Shape>> copies;
    for (const auto& s : shapes) copies.push_back(s->clone());        // polymorphic deep copy
    for (const auto& s : copies) std::cout << "copied shape area " << s->area() << '\n';
    std::cout << "circle area " << c.area() << '\n';
}
```

## Practice

1. Write an abstract `Employee` with pure virtual `pay()` and three concrete classes.
2. Show object slicing by storing derived objects in a `std::vector<Base>`.
3. Implement the template method pattern for a report generator.
4. Why should interface classes have a virtual destructor?

---

[⬅ Day 057](../Day-057-Virtual-Functions-and-Runtime-Polymorphism/README.md) · [🏠 Home](../README.md) · [Day 059 ➡](../Day-059-Multiple-Inheritance-the-Diamond-and-Virtual-Inheritance/README.md)
