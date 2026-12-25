// Day 034 · std::vector in Depth
// Size vs capacity, reserve and reallocation
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <vector>

int main() {
    std::vector<int> v;
    std::size_t lastCap = 0;
    std::cout << "growth pattern of capacity:";
    for (int i = 0; i < 100; ++i) {
        v.push_back(i);
        if (v.capacity() != lastCap) { lastCap = v.capacity(); std::cout << ' ' << lastCap; }
    }
    std::cout << '\n';
    std::vector<int> r;
    r.reserve(100);                                  // one allocation up front
    const int* before = r.data();
    for (int i = 0; i < 100; ++i) r.push_back(i);
    std::cout << "with reserve: capacity " << r.capacity() << ", storage moved? " << std::boolalpha << (before != r.data()) << '\n';
    r.resize(10);
    std::cout << "after resize(10): size " << r.size() << ", capacity " << r.capacity();
    r.shrink_to_fit();
    std::cout << ", after shrink_to_fit capacity " << r.capacity() << '\n';
}
