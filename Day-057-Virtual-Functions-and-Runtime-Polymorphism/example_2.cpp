// Day 057 · Virtual Functions and Runtime Polymorphism
// Why the base destructor must be virtual
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <memory>

struct NoVirtualBase { ~NoVirtualBase() { std::cout << "  ~NoVirtualBase\n"; } };
struct LeakyDerived : NoVirtualBase { ~LeakyDerived() { std::cout << "  ~LeakyDerived (only with a virtual base destructor)\n"; } };

struct GoodBase { virtual ~GoodBase() { std::cout << "  ~GoodBase\n"; } };
struct GoodDerived : GoodBase { ~GoodDerived() override { std::cout << "  ~GoodDerived\n"; } };

int main() {
    std::cout << "deleting through a base pointer with a virtual destructor:\n";
    std::unique_ptr<GoodBase> g = std::make_unique<GoodDerived>();
    g.reset();
    std::cout << "deleting the derived object directly (always fine):\n";
    { LeakyDerived d; }
    // std::unique_ptr<NoVirtualBase> b = std::make_unique<LeakyDerived>();   deleting it is undefined behaviour:
    //                                                                          ~LeakyDerived would be skipped
    std::cout << "rule: a class with virtual functions needs a virtual destructor\n";
}
