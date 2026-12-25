// Day 013 · Assignment Operators, Precedence and Evaluation Order
// Evaluation order: what C++17 guarantees and what it does not
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <string>

std::string order;                      // records the order in which next() is called
int step = 0;

int next(const std::string& who) {
    order += who + " ";
    return ++step;
}

int combine(int a, int b) { return a * 10 + b; }

int main() {
    std::cout << next("first") << ' ' << next("second") << '\n';      // C++17: operands of << left to right
    std::cout << "  order: " << order << "(guaranteed)\n";
    order.clear();
    step = 0;
    int r = combine(next("A"), next("B"));                               // function arguments: unspecified order
    std::cout << "combine(next(A), next(B)) = " << r << ", order: " << order << "(may differ between compilers!)\n";
    order.clear();
    int a = next("left");                                                // separate statements: always in order
    int b = next("right");
    std::cout << "separate statements -> " << a << ", " << b << ", order: " << order << '\n';
}
