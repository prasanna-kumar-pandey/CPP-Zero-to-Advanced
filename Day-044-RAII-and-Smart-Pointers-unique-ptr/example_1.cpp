// Day 044 · RAII and Smart Pointers: unique_ptr
// unique_ptr: automatic deletion and ownership transfer
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <memory>
#include <string>
#include <utility>

struct Sensor {
    std::string name;
    explicit Sensor(std::string n) : name(std::move(n)) { std::cout << "  + " << name << '\n'; }
    ~Sensor() { std::cout << "  - " << name << '\n'; }
};

std::unique_ptr<Sensor> makeSensor(const std::string& n) { return std::make_unique<Sensor>(n); }   // returning moves

void inspect(const Sensor& s) { std::cout << "  inspecting " << s.name << '\n'; }                 // non-owning access

int main() {
    auto a = makeSensor("temperature");
    inspect(*a);
    auto b = std::move(a);                              // ownership moves to b, a becomes null
    std::cout << "a is " << (a ? "set" : "empty") << ", b owns " << b->name << '\n';
    b.reset(new Sensor("pressure"));                    // deletes temperature, owns pressure
    {
        auto local = std::make_unique<Sensor>("vibration");
    }                                                   // vibration deleted here
    std::cout << "end of main\n";
}                                                       // pressure deleted here
