// Day 040 · Pointers: Addresses, Dereferencing and nullptr
// Address-of, dereference and pointer to pointer
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>

int main() {
    int voltage = 230;
    int* p = &voltage;
    std::cout << "voltage = " << voltage << ", address = " << static_cast<void*>(&voltage) << '\n';
    std::cout << "p = " << static_cast<void*>(p) << ", *p = " << *p << ", sizeof(p) = " << sizeof(p) << '\n';
    *p = 240;
    std::cout << "after *p = 240, voltage = " << voltage << '\n';
    int** pp = &p;
    **pp = 250;
    std::cout << "through a pointer to pointer: " << voltage << '\n';
    int* nothing = nullptr;
    if (nothing == nullptr) std::cout << "always check before dereferencing a pointer that may be null\n";
}
