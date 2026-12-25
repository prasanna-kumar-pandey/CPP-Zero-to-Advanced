// Day 040 · Pointers: Addresses, Dereferencing and nullptr
// Pointers to struct members and the arrow operator
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <string>
#include <vector>

struct Meter {
    std::string id;
    double kwh;
};

Meter* findMeter(std::vector<Meter>& meters, const std::string& id) {     // returns a non-owning pointer, or nullptr
    for (auto& m : meters) if (m.id == id) return &m;
    return nullptr;
}

int main() {
    std::vector<Meter> meters{{"EM-1", 120.5}, {"EM-2", 98.0}};
    if (Meter* m = findMeter(meters, "EM-2")) {
        m->kwh += 10;                                // same as (*m).kwh += 10
        std::cout << m->id << " now " << (*m).kwh << " kWh\n";
    }
    if (!findMeter(meters, "EM-9")) std::cout << "EM-9 not found (nullptr)\n";
}
