// Day 048 · Constructors: Default, Parameterized, Initializer Lists, Delegating and explicit
// Aggregates, designated initializers and the cost of assignment in the body
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <string>

struct Point { double x = 0, y = 0; };
struct Line { Point from, to; std::string label = "line"; };

struct Noisy {
    Noisy() { std::cout << "    Noisy default-constructed\n"; }
    Noisy(int) { std::cout << "    Noisy(int)\n"; }
    Noisy& operator=(int) { std::cout << "    Noisy assigned\n"; return *this; }
};

struct ByAssignment { Noisy n; ByAssignment() { n = 5; } };     // default-construct THEN assign
struct ByInitList { Noisy n; ByInitList() : n(5) {} };          // construct once

int main() {
    Point p{.x = 1.5, .y = -2};                                  // C++20 designated initializers
    Line l{.from = {0, 0}, .to = p};
    std::cout << l.label << " from (" << l.from.x << "," << l.from.y << ") to (" << l.to.x << "," << l.to.y << ")\n";
    std::cout << "assignment in the body:\n";
    ByAssignment a;
    std::cout << "initializer list:\n";
    ByInitList b;
}
