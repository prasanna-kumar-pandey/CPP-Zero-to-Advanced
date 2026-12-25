// Day 116 · C++ Concept Questions with Code Proofs
// Proving answers in code: virtual destructors, slicing and vtable size
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <memory>
#include <string>

struct NoVirtualDtor { ~NoVirtualDtor() { std::cout << "  ~NoVirtualDtor\n"; } };
struct BaseV { virtual ~BaseV() { std::cout << "  ~BaseV\n"; } virtual std::string who() const { return "BaseV"; } };
struct DerivedV : BaseV { ~DerivedV() override { std::cout << "  ~DerivedV\n"; } std::string who() const override { return "DerivedV"; } };

struct Plain { int x; };
struct WithVirtual { int x; virtual void f() {} };

int main() {
    std::cout << "deleting through a base pointer with a virtual destructor:\n";
    std::unique_ptr<BaseV> p = std::make_unique<DerivedV>();
    p.reset();                                                     // both destructors run
    DerivedV d;
    BaseV sliced = d;                                              // slicing: the copy is only a BaseV
    BaseV& ref = d;                                                // no slicing through a reference
    std::cout << "sliced.who() = " << sliced.who() << ", ref.who() = " << ref.who() << '\n';
    std::cout << "sizeof(Plain) = " << sizeof(Plain) << ", sizeof(WithVirtual) = " << sizeof(WithVirtual) << " (the extra bytes hold the vptr)\n";
    std::cout << "end of main:\n";
}
