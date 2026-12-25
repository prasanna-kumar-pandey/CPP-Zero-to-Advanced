// Day 046 · Memory Layout, Alignment and Debugging Memory Errors
// Where variables live: printing addresses of each region
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <cstdint>
#include <iostream>
#include <memory>

int globalCounter = 1;                     // static storage

int main() {
    int local = 2;                         // stack
    static int staticLocal = 3;            // static storage
    auto heap = std::make_unique<int>(4);  // heap
    auto addr = [](const void* p) { return reinterpret_cast<std::uintptr_t>(p); };
    std::cout << std::hex;
    std::cout << "global      at 0x" << addr(&globalCounter) << '\n';
    std::cout << "static local at 0x" << addr(&staticLocal) << " (close to the global)\n";
    std::cout << "heap object at 0x" << addr(heap.get()) << '\n';
    std::cout << "stack local at 0x" << addr(&local) << " (usually a very high address)\n" << std::dec;
    std::cout << "values: " << globalCounter + local + staticLocal + *heap << '\n';
}
