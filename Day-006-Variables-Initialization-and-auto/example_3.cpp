// Day 006 · Variables, Initialization and auto
// Scope, shadowing and lifetime
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>

int counter = 100;                       // global (avoid mutable globals in real code)

int main() {
    int x = 1;
    std::cout << "outer x = " << x << '\n';
    {
        int x = 2;                       // shadows the outer x (g++ -Wshadow warns about this)
        int y = 3;
        std::cout << "inner x = " << x << ", y = " << y << '\n';
    }
    // std::cout << y;                   error: y does not exist here
    std::cout << "outer x again = " << x << '\n';

    int counter = 5;                     // local hides the global
    std::cout << "local counter " << counter << ", global counter " << ::counter << '\n';

    for (int i = 0; i < 3; ++i) {
        int square = i * i;              // created and destroyed every iteration
        std::cout << "i=" << i << " square=" << square << '\n';
    }
}
