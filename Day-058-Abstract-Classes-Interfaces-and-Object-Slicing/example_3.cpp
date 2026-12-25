// Day 058 · Abstract Classes, Interfaces and Object Slicing
// Object slicing and a virtual clone()
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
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
