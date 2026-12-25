// Day 046 · Memory Layout, Alignment and Debugging Memory Errors
// What the sanitizers would catch (bugs kept commented out)
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <climits>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> v{1, 2, 3};
    // v[3] = 4;                         ASan: heap-buffer-overflow (vector storage is on the heap)
    // int x = INT_MAX; x += 1;          UBSan: signed integer overflow
    // int* p = new int; delete p; *p;   ASan: heap-use-after-free
    // int s = 1 << 40;                  UBSan: shift exponent too large
    std::cout << "safe version: v.at(2) = " << v.at(2) << ", INT_MAX = " << INT_MAX << '\n';
    std::cout << "compile your own experiments with:\n  g++ -std=c++20 -g -fsanitize=address,undefined bug.cpp -o bug && ./bug\n";
}
