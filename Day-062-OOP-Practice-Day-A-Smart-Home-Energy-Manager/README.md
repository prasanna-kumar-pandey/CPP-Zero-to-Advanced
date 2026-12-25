# Day 062 · OOP Practice Day: A Smart Home Energy Manager

_Object-Oriented Programming_

## Putting OOP together
A small but complete object model:
- An abstract `Appliance` interface with virtual `powerAt(hour)` and `kind()`.
- Concrete appliances: always-on, scheduled, thermostatic (with internal state) and a battery that charges/discharges.
- A `Home` class that **owns** appliances via `std::unique_ptr` (composition), runs a 24-hour simulation, computes energy and bill with a time-of-use tariff, and finds the peak hour.
- Operator overloading (`operator<<`), `enum class`, static helpers and const correctness throughout.

## Examples

### Example 1: A smart home simulation with polymorphic appliances  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <algorithm>
#include <array>
#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

enum class Slot { OffPeak, Normal, Peak };
Slot slotAt(int h) { return h >= 22 || h < 6 ? Slot::OffPeak : h >= 18 ? Slot::Peak : Slot::Normal; }
double rate(Slot s) { return s == Slot::OffPeak ? 4.0 : s == Slot::Normal ? 6.5 : 9.5; }

class Appliance {
public:
    explicit Appliance(std::string name) : name_(std::move(name)) {}
    virtual ~Appliance() = default;
    virtual double powerAt(int hour) = 0;                         // kW during this hour (may change state)
    virtual std::string kind() const = 0;
    const std::string& name() const { return name_; }
    double energy() const { return energy_; }
    void addEnergy(double kwh) { energy_ += kwh; }
private:
    std::string name_;
    double energy_ = 0;
};

class AlwaysOn : public Appliance {
public:
    AlwaysOn(std::string n, double kw) : Appliance(std::move(n)), kw_(kw) {}
    double powerAt(int) override { return kw_; }
    std::string kind() const override { return "always-on"; }
private:
    double kw_;
};

class Scheduled : public Appliance {
public:
    Scheduled(std::string n, double kw, int from, int to) : Appliance(std::move(n)), kw_(kw), from_(from), to_(to) {}
    double powerAt(int h) override { return (from_ <= to_ ? h >= from_ && h < to_ : h >= from_ || h < to_) ? kw_ : 0; }
    std::string kind() const override { return std::format("scheduled {:02}-{:02}h", from_, to_); }
private:
    double kw_;
    int from_, to_;
};

class Thermostatic : public Appliance {                           // a water heater keeping its tank warm
public:
    Thermostatic(std::string n, double kw) : Appliance(std::move(n)), kw_(kw) {}
    double powerAt(int h) override {
        double usage = (h == 7 || h == 8 || h == 20) ? 12 : 1.5;  // hot water drawn in the morning and evening
        temp_ -= usage;
        bool on = temp_ < 55;
        if (on) temp_ += 15;
        return on ? kw_ : 0;
    }
    std::string kind() const override { return "thermostatic"; }
private:
    double kw_, temp_ = 60;
};

class HomeBattery : public Appliance {                            // charges off-peak, discharges at peak (negative power)
public:
    HomeBattery(std::string n, double capacity, double kw) : Appliance(std::move(n)), cap_(capacity), kw_(kw) {}
    double powerAt(int h) override {
        Slot s = slotAt(h);
        if (s == Slot::OffPeak && stored_ < cap_) { double p = std::min(kw_, cap_ - stored_); stored_ += p; return p; }
        if (s == Slot::Peak && stored_ > 0) { double p = std::min(kw_, stored_); stored_ -= p; return -p; }
        return 0;
    }
    std::string kind() const override { return std::format("battery {:.0f} kWh", cap_); }
private:
    double cap_, kw_, stored_ = 0;
};

class Home {
public:
    void add(std::unique_ptr<Appliance> a) { appliances_.push_back(std::move(a)); }
    void simulateDay() {
        for (int h = 0; h < 24; ++h) {
            double total = 0;
            for (auto& a : appliances_) { double p = a->powerAt(h); a->addEnergy(p); total += p; }
            hourly_[static_cast<std::size_t>(h)] = total;
            bill_ += total * rate(slotAt(h));
        }
    }
    friend std::ostream& operator<<(std::ostream& os, const Home& home) {
        for (const auto& a : home.appliances_) os << std::format("  {:<14} {:<20} {:7.2f} kWh\n", a->name(), a->kind(), a->energy());
        int peak = 0;
        for (int h = 1; h < 24; ++h) if (home.hourly_[static_cast<std::size_t>(h)] > home.hourly_[static_cast<std::size_t>(peak)]) peak = h;
        double total = 0;
        for (double x : home.hourly_) total += x;
        os << std::format("  total {:.2f} kWh, bill Rs {:.2f}, peak {:.2f} kW at {:02}:00\n  load:", total, home.bill_, home.hourly_[static_cast<std::size_t>(peak)], peak);
        for (double x : home.hourly_) os << std::format(" {:.1f}", x);
        return os << "  (kW in each hour)";
    }
private:
    std::vector<std::unique_ptr<Appliance>> appliances_;
    std::array<double, 24> hourly_{};
    double bill_ = 0;
};

int main() {
    Home home;
    home.add(std::make_unique<AlwaysOn>("Fridge", 0.15));
    home.add(std::make_unique<Scheduled>("AC bedroom", 1.5, 22, 6));
    home.add(std::make_unique<Scheduled>("Lights", 0.3, 18, 23));
    home.add(std::make_unique<Scheduled>("Washing mc", 0.5, 10, 12));
    home.add(std::make_unique<Thermostatic>("Geyser", 2.0));
    home.add(std::make_unique<HomeBattery>("Battery", 5, 1.25));
    home.simulateDay();
    std::cout << home << '\n';
}
```

### Example 2: The same home without the battery: comparing designs through the interface  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <format>
#include <iostream>
#include <memory>
#include <vector>

struct Device {
    virtual ~Device() = default;
    virtual double kwAt(int hour) const = 0;
};
struct Fixed : Device { double kw; int from, to; Fixed(double k, int f, int t) : kw(k), from(f), to(t) {} double kwAt(int h) const override { return (from <= to ? h >= from && h < to : h >= from || h < to) ? kw : 0; } };
struct Shiftable : Device { double kw; int hours; int start; Shiftable(double k, int hrs, int s) : kw(k), hours(hrs), start(s) {} double kwAt(int h) const override { return h >= start && h < start + hours ? kw : 0; } };

double cost(const std::vector<std::unique_ptr<Device>>& ds) {
    double c = 0;
    for (int h = 0; h < 24; ++h) {
        double r = h >= 22 || h < 6 ? 4.0 : h >= 18 ? 9.5 : 6.5;
        for (const auto& d : ds) c += d->kwAt(h) * r;
    }
    return c;
}

int main() {
    for (int start : {19, 14, 2}) {                      // when should the EV charge?
        std::vector<std::unique_ptr<Device>> home;
        home.push_back(std::make_unique<Fixed>(0.15, 0, 24));
        home.push_back(std::make_unique<Fixed>(1.5, 22, 6));
        home.push_back(std::make_unique<Shiftable>(3.3, 3, start));    // EV charger: 3.3 kW for 3 hours
        std::cout << std::format("EV charging from {:02}:00 -> daily cost Rs {:.2f}\n", start, cost(home));
    }
}
```

### Example 3: Writing the appliance list to a report with operator<< chains  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <string>
#include <vector>

struct Appliance { std::string name; double watts; double hours; };

std::ostream& operator<<(std::ostream& os, const Appliance& a) {
    return os << a.name << " (" << a.watts << " W x " << a.hours << " h = " << a.watts * a.hours / 1000 << " kWh/day)";
}

std::ostream& operator<<(std::ostream& os, const std::vector<Appliance>& list) {
    double total = 0;
    for (const auto& a : list) { os << "  " << a << '\n'; total += a.watts * a.hours / 1000; }
    return os << "  total " << total << " kWh/day, about " << total * 30 << " kWh/month";
}

int main() {
    std::vector<Appliance> home{{"Fridge", 150, 24}, {"Fan", 75, 10}, {"TV", 120, 4}, {"Laptop", 65, 6}};
    std::cout << "Home appliances:\n" << home << '\n';
}
```

## Practice

1. Add a solar panel appliance with negative power during the day.
2. Make the battery strategy configurable (an injected policy object).
3. Print a per-slot energy breakdown (off-peak / normal / peak).
4. Draw a class diagram of the smart home model.

---

[⬅ Day 061](../Day-061-enum-class-Nested-Types-Composition-and-Aggregation/README.md) · [🏠 Home](../README.md) · [Day 063 ➡](../Day-063-Function-Templates-and-Argument-Deduction/README.md)
