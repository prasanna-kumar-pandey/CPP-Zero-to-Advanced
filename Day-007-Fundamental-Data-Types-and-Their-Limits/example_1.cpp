// Day 007 · Fundamental Data Types and Their Limits
// Sizes and limits of the fundamental types
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <cstdint>
#include <iostream>
#include <limits>

int main() {
    std::cout << "type          bytes  min                    max\n";
    std::cout << "short         " << sizeof(short) << "      " << std::numeric_limits<short>::min() << "                 " << std::numeric_limits<short>::max() << '\n';
    std::cout << "int           " << sizeof(int) << "      " << std::numeric_limits<int>::min() << "            " << std::numeric_limits<int>::max() << '\n';
    std::cout << "long long     " << sizeof(long long) << "      " << std::numeric_limits<long long>::min() << "   " << std::numeric_limits<long long>::max() << '\n';
    std::cout << "unsigned int  " << sizeof(unsigned) << "      0                      " << std::numeric_limits<unsigned>::max() << '\n';
    std::cout << "float         " << sizeof(float) << "      digits " << std::numeric_limits<float>::digits10 << ", max " << std::numeric_limits<float>::max() << '\n';
    std::cout << "double        " << sizeof(double) << "      digits " << std::numeric_limits<double>::digits10 << ", epsilon " << std::numeric_limits<double>::epsilon() << '\n';
    std::cout << "int8_t " << sizeof(std::int8_t) << ", int64_t " << sizeof(std::int64_t) << ", size_t " << sizeof(std::size_t) << ", bool " << sizeof(bool) << '\n';
}
