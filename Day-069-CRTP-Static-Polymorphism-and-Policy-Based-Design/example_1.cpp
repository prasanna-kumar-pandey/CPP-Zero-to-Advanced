// Day 069 · CRTP, Static Polymorphism and Policy-Based Design
// CRTP for static polymorphism
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <numbers>

template <typename Derived>
class Shape {
public:
    double area() const { return self().areaImpl(); }
    double perimeter() const { return self().perimeterImpl(); }
    void describe() const { std::cout << Derived::name() << ": area " << area() << ", perimeter " << perimeter() << '\n'; }
private:
    const Derived& self() const { return static_cast<const Derived&>(*this); }
};

class Circle : public Shape<Circle> {
public:
    explicit Circle(double r) : r_(r) {}
    double areaImpl() const { return std::numbers::pi * r_ * r_; }
    double perimeterImpl() const { return 2 * std::numbers::pi * r_; }
    static const char* name() { return "circle"; }
private:
    double r_;
};

class Rect : public Shape<Rect> {
public:
    Rect(double w, double h) : w_(w), h_(h) {}
    double areaImpl() const { return w_ * h_; }
    double perimeterImpl() const { return 2 * (w_ + h_); }
    static const char* name() { return "rectangle"; }
private:
    double w_, h_;
};

template <typename S>
double paintNeeded(const Shape<S>& s, double litresPerM2) { return s.area() * litresPerM2; }    // resolved at compile time

int main() {
    Circle c(1.5);
    Rect r(3, 4);
    c.describe();
    r.describe();
    std::cout << "paint: " << paintNeeded(c, 0.12) << " L and " << paintNeeded(r, 0.12) << " L\n";
}
