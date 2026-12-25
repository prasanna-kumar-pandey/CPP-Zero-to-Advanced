// Day 047 · Classes and Objects: struct vs class, Members and Access
// Objects on the stack, on the heap and in containers
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Motor {
public:
    void set(std::string name, double kw) { name_ = std::move(name); kw_ = kw; }
    double inputKw(double efficiency) const { return kw_ / efficiency; }
    const std::string& name() const { return name_; }
private:
    std::string name_;
    double kw_ = 0;
};

int main() {
    Motor m;                                        // stack
    m.set("pump", 7.5);
    auto h = std::make_unique<Motor>();             // heap, owned by a smart pointer
    h->set("compressor", 15);
    std::vector<Motor> plant(3);                    // three default motors in a container
    plant[0].set("fan-1", 2.2); plant[1].set("fan-2", 2.2); plant[2].set("conveyor", 5.5);
    double total = m.inputKw(0.9) + h->inputKw(0.92);
    for (const auto& x : plant) total += x.inputKw(0.88);
    std::cout << "objects: " << m.name() << ", " << h->name() << ", " << plant.size() << " in a vector; total input " << total << " kW\n";
    std::cout << "sizeof(Motor) = " << sizeof(Motor) << " bytes (only the data members, functions are shared)\n";
}
