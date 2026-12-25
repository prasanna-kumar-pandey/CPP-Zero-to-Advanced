// Day 049 · Destructors, Object Lifetime and RAII Classes
// Construction and destruction order
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <string>

struct Trace {
    std::string name;
    explicit Trace(std::string n) : name(std::move(n)) { std::cout << "  ctor " << name << '\n'; }
    ~Trace() { std::cout << "  dtor " << name << '\n'; }
};

struct Panel {
    Trace breaker{"breaker (member 1)"};
    Trace meter{"meter (member 2)"};
    Panel() { std::cout << "  Panel body\n"; }
    ~Panel() { std::cout << "  ~Panel body\n"; }
};

int main() {
    std::cout << "locals:\n";
    {
        Trace a("a");
        Trace b("b");
    }
    std::cout << "members:\n";
    {
        Panel p;
    }
    std::cout << "temporary:\n";
    auto len = Trace("temp").name.size();          // the temporary dies at the end of this statement
    std::cout << "  length " << len << '\n';
    std::cout << "temporary bound to const& lives longer:\n";
    {
        const Trace& ref = Trace("extended");
        std::cout << "  still alive: " << ref.name << '\n';
    }
}
