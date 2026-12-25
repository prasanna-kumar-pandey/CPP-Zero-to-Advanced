// Day 057 · Virtual Functions and Runtime Polymorphism
// The vtable cost, override/final checks and virtual calls in constructors
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>

struct Plain { double x; };
struct Poly { virtual ~Poly() = default; virtual void f() {} double x; };

struct Base {
    Base() { std::cout << "  Base constructor calls name(): " << name() << '\n'; }
    virtual ~Base() = default;
    virtual const char* name() const { return "Base"; }
};

struct Derived : Base {
    Derived() { std::cout << "  Derived constructor calls name(): " << name() << '\n'; }
    const char* name() const override { return "Derived"; }
    // const char* nmae() const override { return "x"; }   error: marked override but does not override
};

int main() {
    std::cout << "sizeof(Plain) = " << sizeof(Plain) << ", sizeof(Poly) = " << sizeof(Poly) << " (extra hidden vtable pointer)\n";
    Derived d;
    const Base& b = d;
    std::cout << "  after construction, through a Base&: " << b.name() << '\n';
}
