// Day 102 · The Preprocessor: Macros, Conditional Compilation and Include Guards
// Conditional compilation, predefined macros and platform checks
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>

#ifndef DEBUG_LEVEL
#define DEBUG_LEVEL 1                                // can be overridden: g++ -DDEBUG_LEVEL=2
#endif

#if DEBUG_LEVEL >= 2
#define LOG(msg) std::cout << "[" << __FILE__ << ":" << __LINE__ << " " << __func__ << "] " << msg << '\n'
#elif DEBUG_LEVEL == 1
#define LOG(msg) std::cout << "[log] " << msg << '\n'
#else
#define LOG(msg) ((void)0)
#endif

int main() {
    LOG("controller starting");
#if defined(_WIN32)
    std::cout << "built for Windows\n";
#elif defined(__linux__)
    std::cout << "built for Linux\n";
#elif defined(__APPLE__)
    std::cout << "built for macOS\n";
#endif
    std::cout << "C++ standard: " << __cplusplus << (__cplusplus >= 202002L ? " (C++20 or later)" : "") << '\n';
#if __has_include(<format>)
    std::cout << "<format> is available\n";
#endif
#ifdef NDEBUG
    std::cout << "release build: assert() is disabled\n";
#else
    std::cout << "debug build: assert() is active\n";
#endif
    LOG("done");
}
