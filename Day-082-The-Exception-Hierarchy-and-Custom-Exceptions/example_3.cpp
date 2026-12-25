// Day 082 · The Exception Hierarchy and Custom Exceptions
// Nested exceptions and exception_ptr
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

void loadConfig() { throw std::runtime_error("file 'grid.cfg' not found"); }

void startController() {
    try { loadConfig(); }
    catch (...) { std::throw_with_nested(std::runtime_error("controller failed to start")); }   // add context, keep the cause
}

void printNested(const std::exception& e, int depth = 0) {
    std::cout << std::string(static_cast<std::size_t>(depth) * 2, ' ') << "- " << e.what() << '\n';
    try { std::rethrow_if_nested(e); }
    catch (const std::exception& inner) { printNested(inner, depth + 1); }
}

int main() {
    try { startController(); }
    catch (const std::exception& e) { printNested(e); }
    std::exception_ptr saved;
    try { throw std::logic_error("stored for later"); }
    catch (...) { saved = std::current_exception(); }               // can be moved to another thread
    try { if (saved) std::rethrow_exception(saved); }
    catch (const std::exception& e) { std::cout << "rethrown later: " << e.what() << '\n'; }
}
