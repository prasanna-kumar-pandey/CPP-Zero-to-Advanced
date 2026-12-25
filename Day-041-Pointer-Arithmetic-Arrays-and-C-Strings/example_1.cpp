// Day 041 · Pointer Arithmetic, Arrays and C Strings
// Walking an array with pointers
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>

int main() {
    double v[] = {229.5, 231.0, 230.2, 228.7, 232.1};
    double* begin = v;
    double* end = v + 5;                              // one past the end
    for (double* p = begin; p != end; ++p) std::cout << *p << ' ';
    std::cout << "\nv[2] = " << v[2] << ", *(v + 2) = " << *(v + 2) << ", 2[v] = " << 2[v] << " (curiosity)\n";
    std::cout << "distance end - begin = " << end - begin << ", bytes between = " << (reinterpret_cast<char*>(end) - reinterpret_cast<char*>(begin)) << '\n';
    double* maxPtr = begin;
    for (double* p = begin + 1; p != end; ++p) if (*p > *maxPtr) maxPtr = p;
    std::cout << "max " << *maxPtr << " at index " << maxPtr - begin << '\n';
}
