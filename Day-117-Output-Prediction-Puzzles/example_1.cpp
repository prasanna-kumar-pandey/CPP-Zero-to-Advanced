// Day 117 · Output Prediction Puzzles
// Puzzle set 1: construction order, virtual calls in constructors and default arguments
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>

struct Member { Member(const char* n) { std::cout << "member " << n << '\n'; } };

struct Base {
    Base() { std::cout << "Base ctor calls hello(): "; hello(); }       // virtual call inside a constructor
    virtual ~Base() { std::cout << "~Base\n"; }
    virtual void hello() const { std::cout << "Base::hello\n"; }
    virtual void show(int x = 1) const { std::cout << "Base::show " << x << '\n'; }
};

struct Derived : Base {
    Member b{"b"};
    Member a{"a"};
    Derived() { std::cout << "Derived ctor body\n"; }
    ~Derived() override { std::cout << "~Derived\n"; }
    void hello() const override { std::cout << "Derived::hello\n"; }
    void show(int x = 2) const override { std::cout << "Derived::show " << x << '\n'; }
};

int main() {
    Derived d;                     // Q1: in which order are things printed?
    const Base& r = d;
    r.hello();                     // Q2: which hello?
    r.show();                      // Q3: which function, which default argument?
    d.show();                      // Q4
}
// Answers: Base ctor runs first and calls Base::hello (the Derived part does not exist yet);
// members are built in declaration order (b then a); r.show() calls Derived::show with the
// default argument of the STATIC type (1); d.show() uses 2; destruction is the reverse order.
