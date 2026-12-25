// Day 081 · Exceptions: throw, try, catch and Stack Unwinding
// Stack unwinding: destructors run while the exception travels up
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <stdexcept>
#include <string>

struct Trace {
    std::string name;
    explicit Trace(std::string n) : name(std::move(n)) { std::cout << "  enter " << name << '\n'; }
    ~Trace() { std::cout << "  leave " << name << " (destructor)\n"; }
};

void level3(int x) {
    Trace t("level3");
    if (x < 0) throw std::runtime_error("negative value in level3");
    std::cout << "  level3 finished normally\n";
}
void level2(int x) { Trace t("level2"); level3(x); std::cout << "  never printed when level3 throws\n"; }
void level1(int x) { Trace t("level1"); level2(x); }

int main() {
    try {
        level1(-5);
    } catch (const std::exception& e) {
        std::cout << "caught in main: " << e.what() << '\n';
    }
    std::cout << "--- now without an error ---\n";
    level1(5);
}
