// Day 074 · Container Adapters: stack, queue and priority_queue
// priority_queue: triage order, a min-heap and top-K
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <functional>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

struct Patient { std::string name; int severity; int arrival; };
struct ByUrgency {
    bool operator()(const Patient& a, const Patient& b) const {      // returns true if a has LOWER priority
        if (a.severity != b.severity) return a.severity < b.severity;
        return a.arrival > b.arrival;
    }
};

int main() {
    std::priority_queue<Patient, std::vector<Patient>, ByUrgency> er;
    er.push({"Kabir", 3, 1}); er.push({"Leela", 9, 2}); er.push({"Manav", 5, 3}); er.push({"Nidhi", 9, 4}); er.push({"Ojas", 1, 5});
    while (!er.empty()) { const auto& p = er.top(); std::cout << "treat " << p.name << " (severity " << p.severity << ")\n"; er.pop(); }

    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;   // keep the 3 largest loads
    for (int x : {42, 87, 15, 66, 93, 28, 71, 55}) { minHeap.push(x); if (minHeap.size() > 3) minHeap.pop(); }
    std::cout << "top 3 loads:";
    while (!minHeap.empty()) { std::cout << ' ' << minHeap.top(); minHeap.pop(); }
    std::cout << '\n';
}
