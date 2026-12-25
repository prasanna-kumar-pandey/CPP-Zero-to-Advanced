// Day 115 · Greedy Algorithms, Two Pointers, Sliding Windows and Binary Search on the Answer
// Greedy: activity selection and fractional knapsack
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Booking { std::string who; int start, end; };
struct Fuel { std::string name; double kg, energyMJ; };

int main() {
    std::vector<Booking> lab{{"Asha", 9, 11}, {"Bilal", 10, 12}, {"Chirag", 11, 13}, {"Disha", 12, 14}, {"Esha", 13, 15}, {"Farhan", 8, 9}, {"Gita", 14, 17}};
    std::sort(lab.begin(), lab.end(), [](const Booking& a, const Booking& b) { return a.end < b.end; });   // earliest finish first
    int freeAt = 0;
    std::cout << "lab slots granted:";
    for (const auto& b : lab) if (b.start >= freeAt) { std::cout << ' ' << b.who << '(' << b.start << '-' << b.end << ')'; freeAt = b.end; }
    std::vector<Fuel> fuels{{"coal", 50, 1200}, {"biomass", 40, 600}, {"diesel", 20, 900}, {"lpg", 10, 500}};
    std::sort(fuels.begin(), fuels.end(), [](const Fuel& a, const Fuel& b) { return a.energyMJ / a.kg > b.energyMJ / b.kg; });   // best energy per kg first
    double capacity = 60, energy = 0;
    std::cout << "\ntruck (60 kg):";
    for (const auto& f : fuels) {
        double take = std::min(capacity, f.kg);
        if (take <= 0) break;
        energy += take * f.energyMJ / f.kg;
        capacity -= take;
        std::cout << ' ' << take << " kg " << f.name;
    }
    std::cout << " -> " << energy << " MJ\n";
}
