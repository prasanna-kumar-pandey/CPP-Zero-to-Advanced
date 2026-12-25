// Day 052 · Operator Overloading I: Arithmetic, Comparison and the Spaceship Operator
// A Money class with integer paise and safe arithmetic
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <compare>
#include <cstdlib>
#include <format>
#include <iostream>
#include <string>

class Money {
public:
    static Money rupees(long long r, int paise = 0) { return Money(r * 100 + paise); }
    Money& operator+=(Money o) { paise_ += o.paise_; return *this; }
    Money& operator-=(Money o) { paise_ -= o.paise_; return *this; }
    Money operator*(double factor) const { return Money(static_cast<long long>(paise_ * factor + (paise_ >= 0 ? 0.5 : -0.5))); }
    auto operator<=>(const Money&) const = default;
    std::string str() const { return std::format("Rs {}{}.{:02}", paise_ < 0 ? "-" : "", std::llabs(paise_) / 100, std::llabs(paise_) % 100); }
private:
    explicit Money(long long paise) : paise_(paise) {}
    long long paise_;
};

Money operator+(Money a, Money b) { return a += b; }
Money operator-(Money a, Money b) { return a -= b; }

int main() {
    Money price = Money::rupees(1499, 50), gst = price * 0.18, total = price + gst;
    std::cout << price.str() << " + GST " << gst.str() << " = " << total.str() << '\n';
    Money budget = Money::rupees(1700);
    std::cout << "within budget? " << std::boolalpha << (total <= budget) << ", left " << (budget - total).str() << '\n';
}
