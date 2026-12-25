// Day 002 · Setting Up: Compiler, Editor, Build Commands and CMake
// A program that reports compiler details
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <climits>
#include <iostream>

int main() {
#if defined(__clang__)
    std::cout << "compiler: Clang " << __clang_major__ << "." << __clang_minor__ << '\n';
#elif defined(__GNUC__)
    std::cout << "compiler: GCC " << __GNUC__ << "." << __GNUC_MINOR__ << '\n';
#elif defined(_MSC_VER)
    std::cout << "compiler: MSVC " << _MSC_VER << '\n';
#endif
    std::cout << "C++ standard value: " << __cplusplus << '\n';
    std::cout << "bits in a byte: " << CHAR_BIT << ", sizeof(void*): " << sizeof(void*) << " bytes ("
              << sizeof(void*) * CHAR_BIT << "-bit program)\n";
    std::cout << "compiled on " << __DATE__ << '\n';
}
