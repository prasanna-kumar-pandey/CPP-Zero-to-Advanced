// Day 046 · Memory Layout, Alignment and Debugging Memory Errors
// sizeof, padding and member ordering
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <cstddef>
#include <iostream>

struct Bad {           // 1 + (7 padding) + 8 + 1 + (3 padding) + 4 + (pad to 8) = 24
    char flag;
    double value;
    char phase;
    int count;
};

struct Good {          // 8 + 4 + 1 + 1 + (2 padding) = 16
    double value;
    int count;
    char flag;
    char phase;
};

struct alignas(64) CacheLine { int counter; };    // one per cache line: no false sharing

int main() {
    std::cout << "sizeof(Bad) = " << sizeof(Bad) << ", sizeof(Good) = " << sizeof(Good) << '\n';
    std::cout << "offsets in Bad: flag " << offsetof(Bad, flag) << ", value " << offsetof(Bad, value) << ", phase " << offsetof(Bad, phase) << ", count " << offsetof(Bad, count) << '\n';
    std::cout << "alignof(double) = " << alignof(double) << ", sizeof(CacheLine) = " << sizeof(CacheLine) << '\n';
    std::cout << "an array of 1 million Bad uses " << sizeof(Bad) * 1'000'000 / 1024 << " KB, Good uses " << sizeof(Good) * 1'000'000 / 1024 << " KB\n";
}
