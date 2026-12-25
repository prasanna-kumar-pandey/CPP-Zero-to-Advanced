// Day 060 · RTTI: dynamic_cast and typeid, and Alternatives with std::variant
// std::variant and std::visit: polymorphism without inheritance
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <cmath>
#include <iostream>
#include <string>
#include <variant>
#include <vector>

struct Circle { double r; };
struct Rect { double w, h; };
struct Triangle { double a, b, c; };
using Shape = std::variant<Circle, Rect, Triangle>;

template <typename... Fs> struct overloaded : Fs... { using Fs::operator()...; };   // lambda overload set

double area(const Shape& s) {
    return std::visit(overloaded{
        [](const Circle& c) { return 3.14159265 * c.r * c.r; },
        [](const Rect& r) { return r.w * r.h; },
        [](const Triangle& t) { double p = (t.a + t.b + t.c) / 2; return std::sqrt(p * (p - t.a) * (p - t.b) * (p - t.c)); },
    }, s);
}

int main() {
    std::vector<Shape> shapes{Circle{1}, Rect{2, 3}, Triangle{3, 4, 5}};
    for (const auto& s : shapes) std::cout << "index " << s.index() << " area " << area(s) << '\n';
    Shape s = Rect{1, 1};
    if (std::holds_alternative<Rect>(s)) std::cout << "it holds a Rect of width " << std::get<Rect>(s).w << '\n';
    if (auto* c = std::get_if<Circle>(&s); !c) std::cout << "get_if<Circle> returned nullptr\n";
    std::cout << "sizeof(Shape) = " << sizeof(Shape) << " (no heap allocation)\n";
}
