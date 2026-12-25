// Day 061 · enum class, Nested Types, Composition and Aggregation
// Composition over inheritance: swapping a strategy object at run time
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <format>
#include <iostream>
#include <memory>
#include <string>

struct PowerSource {
    virtual ~PowerSource() = default;
    virtual std::string type() const = 0;
    virtual double costPerKm() const = 0;
};
struct PetrolEngine : PowerSource { std::string type() const override { return "petrol"; } double costPerKm() const override { return 105.0 / 16; } };
struct ElectricMotor : PowerSource { std::string type() const override { return "electric"; } double costPerKm() const override { return 8.0 * 0.15; } };

class Car {                                          // HAS-A power source (composition)
public:
    Car(std::string model, std::unique_ptr<PowerSource> p) : model_(std::move(model)), power_(std::move(p)) {}
    void convert(std::unique_ptr<PowerSource> p) { power_ = std::move(p); }
    std::string trip(double km) const { return std::format("{} ({}): {:.0f} km costs Rs {:.2f}", model_, power_->type(), km, km * power_->costPerKm()); }
private:
    std::string model_;
    std::unique_ptr<PowerSource> power_;
};

int main() {
    Car car("Hatchback", std::make_unique<PetrolEngine>());
    std::cout << car.trip(1200) << '\n';
    car.convert(std::make_unique<ElectricMotor>());   // impossible if Car inherited from PetrolCar
    std::cout << car.trip(1200) << '\n';
}
