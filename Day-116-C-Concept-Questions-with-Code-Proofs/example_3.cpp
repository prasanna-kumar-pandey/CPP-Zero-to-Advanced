// Day 116 · C++ Concept Questions with Code Proofs
// Iterator invalidation and the explicit keyword
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <list>
#include <vector>

struct Ohms {
    explicit Ohms(double v) : value(v) {}
    double value;
};
double current(double volts, Ohms r) { return volts / r.value; }

int main() {
    std::vector<int> v{1, 2, 3};
    v.reserve(3);
    auto cap = v.capacity();
    auto* addressBefore = v.data();
    v.push_back(4);                                             // exceeds capacity -> reallocation
    std::cout << "capacity " << cap << " -> " << v.capacity() << ", storage moved: " << std::boolalpha << (addressBefore != v.data()) << " (old iterators would dangle)\n";
    std::vector<int> evens{1, 2, 3, 4, 5, 6};
    for (auto it = evens.begin(); it != evens.end();) {
        if (*it % 2) it = evens.erase(it);                      // erase returns the next valid iterator
        else ++it;
    }
    for (int e : evens) std::cout << e << ' ';
    std::list<int> l{10, 20, 30};
    auto keep = std::next(l.begin());
    l.push_front(5);
    l.push_back(40);
    std::cout << "| list iterator still valid: " << *keep << '\n';
    std::cout << "I = " << current(230, Ohms(46)) << " A\n";
    // current(230, 46);   error: explicit constructor blocks the implicit conversion int -> Ohms
}
