// Day 062 · OOP Practice Day: A Smart Home Energy Manager
// A smart home simulation with polymorphic appliances
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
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
