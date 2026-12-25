// Day 058 · Abstract Classes, Interfaces and Object Slicing
// Interfaces and implementing several of them
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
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
