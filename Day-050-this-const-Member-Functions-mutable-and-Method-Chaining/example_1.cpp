// Day 050 · this, const Member Functions, mutable and Method Chaining
// Method chaining by returning *this
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <format>
#include <iostream>
#include <string>

class Invoice {
public:
    Invoice& to(std::string customer) { customer_ = std::move(customer); return *this; }
    Invoice& add(const std::string& item, int qty, double rate) {
        lines_ += std::format("  {:<18} {:>3} x {:>8.2f} = {:>9.2f}\n", item, qty, rate, qty * rate);
        total_ += qty * rate;
        return *this;
    }
    Invoice& discount(double percent) {
        double d = total_ * percent / 100;
        lines_ += std::format("  {:<33} -{:>9.2f}\n", std::format("discount {}%", percent), d);
        total_ -= d;
        return *this;
    }
    void print() const { std::cout << "Invoice for " << customer_ << '\n' << lines_ << std::format("  {:<33} {:>10.2f}\n", "TOTAL", total_); }
private:
    std::string customer_ = "walk-in", lines_;
    double total_ = 0;
};

int main() {
    Invoice().to("Sharma Electricals").add("Solar panel 540W", 6, 13500).add("Inverter 5 kW", 1, 48000).add("DC cable (m)", 40, 95).discount(5).print();
}
