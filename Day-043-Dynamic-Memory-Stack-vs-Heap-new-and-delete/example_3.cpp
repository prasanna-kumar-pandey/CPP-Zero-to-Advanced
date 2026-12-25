// Day 043 · Dynamic Memory: Stack vs Heap, new and delete
// Common memory bugs (shown safely, the dangerous lines are commented)
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <memory>
#include <vector>

int main() {
    // 1. leak:            int* p = new int(5);  ... no delete
    // 2. double delete:   delete p; delete p;
    // 3. use after free:  delete p; std::cout << *p;
    // 4. mismatch:        int* a = new int[10]; delete a;      (must be delete[])
    // 5. dangling:        int* q; { int x = 5; q = &x; }  *q = 1;
    // Build with  -fsanitize=address  and AddressSanitizer reports every one of these.

    auto p = std::make_unique<int>(5);              // the modern versions free themselves
    std::vector<int> a(10, 0);
    std::cout << "*p = " << *p << ", a.size() = " << a.size() << '\n';
    int* raw = new int(7);
    delete raw;
    raw = nullptr;                                  // if you must use raw pointers, null them after delete
    delete raw;                                     // deleting nullptr is safe (does nothing)
    std::cout << "no leaks, no double frees\n";
}
