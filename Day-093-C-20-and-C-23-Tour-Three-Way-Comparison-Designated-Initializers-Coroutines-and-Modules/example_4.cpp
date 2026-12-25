// Day 093 · C++20 and C++23 Tour: Three-Way Comparison, Designated Initializers, Coroutines and Modules
// Modules: a two-file sketch (read-only, needs a module-aware build)
// Compile: g++ -std=c++20 -Wall -Wextra example_4.cpp -o example_4
// Run:     ./example_4      (Windows: example_4.exe)
// NORUN
// Modules need special build support (g++ -fmodules-ts, MSVC /std:c++latest, or CMake 3.28+),
// so this file is only an illustration of the syntax.
//
// ---- grid.cppm ----
// export module grid;
// import <string>;
// export namespace grid {
//     double power(double v, double i, double pf) { return v * i * pf; }
//     std::string unit() { return "W"; }
// }
// int helper() { return 1; }          // not exported: invisible to importers
//
// ---- main.cpp ----
// import grid;
// import <iostream>;
// int main() { std::cout << grid::power(230, 10, 0.8) << ' ' << grid::unit() << '\n'; }
//
// Build with GCC:   g++ -std=c++20 -fmodules-ts -xc++-system-header iostream string
//                   g++ -std=c++20 -fmodules-ts grid.cppm main.cpp -o app
// C++23 adds 'import std;' to import the whole standard library at once.
int main() {}
