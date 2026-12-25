// Day 055 · Move Semantics: rvalue References, std::move and the Rules of Five and Zero
// Moving strings and vectors: measuring the difference
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <chrono>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::vector<std::string> big(200'000, std::string(50, 'x'));
    auto t0 = std::chrono::steady_clock::now();
    std::vector<std::string> copied = big;                 // copies 200,000 strings
    auto t1 = std::chrono::steady_clock::now();
    std::vector<std::string> moved = std::move(big);       // steals three pointers
    auto t2 = std::chrono::steady_clock::now();
    std::cout << "copy and move give the same data: " << std::boolalpha << (copied == moved) << '\n';
    std::cout << "move faster than copy: " << ((t2 - t1) < (t1 - t0)) << ", source size after move: " << big.size() << '\n';
    std::string name = "a long name that does not fit in the small string buffer";
    std::vector<std::string> names;
    names.push_back(name);                                  // copy: we still need name
    names.push_back(std::move(name));                       // move: we don't
    std::cout << names.size() << " names; moved-from string is empty: " << name.empty() << '\n';
}
