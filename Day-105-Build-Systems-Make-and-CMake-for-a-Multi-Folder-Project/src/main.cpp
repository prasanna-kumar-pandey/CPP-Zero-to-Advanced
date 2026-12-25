// Day 105 · Build Systems: Make and CMake for a Multi-Folder Project
// The program that uses the library
// Compile: g++ src/main.cpp src/stats.cpp -Iinclude -o app
// Run: ./app (Windows: app.exe)   or simply: make && ./app   or the CMake commands in the README
#include <iostream>
#include <vector>

#include "stats.h"

int main() {
    std::vector<double> loadKw{42.1, 45.3, 39.8, 51.2, 61.0, 58.4, 47.7, 44.9, 72.3, 49.5};
    std::cout << stats::summary(loadKw) << '\n';
    std::cout << "95th percentile demand: " << stats::percentile(loadKw, 95) << " kW\n";
}
