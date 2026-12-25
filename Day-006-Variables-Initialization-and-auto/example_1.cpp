// Day 006 · Variables, Initialization and auto
// Ways to initialize and the danger of narrowing
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>

int main() {
    int a = 5;
    int b(6);
    int c{7};
    int d{};                   // zero
    double ratio{0.75};
    std::cout << a << ' ' << b << ' ' << c << ' ' << d << ' ' << ratio << '\n';

    int fromDouble = static_cast<int>(3.99);   // explicit conversion: 3
    // int bad{3.99};          error: narrowing conversion from double to int
    std::cout << "3.99 converted: " << fromDouble << '\n';

    unsigned char small = 200;
    small += 100;                               // wraps around (300 - 256)
    std::cout << "unsigned char 200 + 100 = " << static_cast<int>(small) << '\n';
}
