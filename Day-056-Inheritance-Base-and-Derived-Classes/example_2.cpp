// Day 056 · Inheritance: Base and Derived Classes
// Construction and destruction order with inheritance and members
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>

struct Part { const char* n; explicit Part(const char* s) : n(s) { std::cout << "  + member " << n << '\n'; } ~Part() { std::cout << "  - member " << n << '\n'; } };

struct Base {
    Base() { std::cout << "  + Base\n"; }
    ~Base() { std::cout << "  - Base\n"; }
};

struct Derived : Base {
    Part a{"a"};
    Part b{"b"};
    Derived() { std::cout << "  + Derived body\n"; }
    ~Derived() { std::cout << "  - Derived body\n"; }
};

int main() {
    std::cout << "creating:\n";
    {
        Derived d;
        std::cout << "destroying:\n";
    }
}
