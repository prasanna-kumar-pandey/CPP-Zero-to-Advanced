// Day 054 · Copy Semantics: Copy Constructor, Copy Assignment and the Rule of Three
// When copies happen: passing and returning by value
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <string>

struct Tracker {
    std::string name;
    explicit Tracker(std::string n) : name(std::move(n)) {}
    Tracker(const Tracker& o) : name(o.name + "'") { std::cout << "  copy -> " << name << '\n'; }
    Tracker& operator=(const Tracker& o) { name = o.name + "="; std::cout << "  assign -> " << name << '\n'; return *this; }
};

void byValue(Tracker t) { std::cout << "  inside byValue: " << t.name << '\n'; }
void byRef(const Tracker& t) { std::cout << "  inside byRef: " << t.name << '\n'; }
Tracker make() { return Tracker("made"); }           // guaranteed copy elision (C++17): no copy

int main() {
    Tracker a("a");
    std::cout << "pass by value:\n";  byValue(a);
    std::cout << "pass by const&:\n"; byRef(a);
    std::cout << "copy-initialise:\n"; Tracker b = a;
    std::cout << "assign:\n"; b = a;
    std::cout << "return by value:\n"; Tracker c = make();
    std::cout << "  got " << c.name << " without any copy\n";
}
