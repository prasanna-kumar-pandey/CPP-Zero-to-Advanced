// Day 002 · Setting Up: Compiler, Editor, Build Commands and CMake
// The program built by CMakeLists.txt
// Compile: g++ -std=c++20 -Wall -Wextra main.cpp -o main
// Run:     ./main      (Windows: main.exe)
#include <iostream>

int main() {
    std::cout << "Built with CMake: cmake -S . -B build && cmake --build build\n";
    std::cout << "or directly:      g++ -std=c++20 main.cpp -o app\n";
}
