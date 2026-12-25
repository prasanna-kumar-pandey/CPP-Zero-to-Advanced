// Day 104 · Undefined Behaviour and Sanitizers
// A catalogue of UB patterns and their safe versions
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <array>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

// UB: returning a reference to a local
// const std::string& badName() { std::string s = "temp"; return s; }
std::string goodName() { return "temp"; }                    // return by value (moved, cheap)

int main() {
    std::array<int, 3> a{1, 2, 3};
    // a[3] = 4;                                              // UB: out of bounds (ASan reports it)
    try { a.at(3) = 4; } catch (const std::out_of_range&) { std::cout << "at(3) throws instead of corrupting memory\n"; }

    // int x; std::cout << x;                                 // UB: uninitialised read
    int x{};
    std::cout << "value-initialised x = " << x << '\n';

    std::vector<int> v{1, 2, 3};
    int& first = v[0];
    v.push_back(4);                                           // may reallocate: 'first' could now dangle
    (void)first;                                              // using it here would be UB
    int& firstAgain = v[0];                                   // take references after the change
    std::cout << "re-fetched first element " << firstAgain << '\n';

    auto p = std::make_unique<int>(5);
    int* raw = p.get();
    p.reset();                                                // raw now dangles: *raw would be use-after-free
    raw = nullptr;
    std::cout << "after reset raw is " << (raw ? "valid" : "null, so we cannot misuse it") << '\n';

    int shift = 40;
    unsigned long long safe = shift < 64 ? (1ULL << shift) : 0;   // 1 << 40 on a 32-bit int would be UB
    std::cout << "1 << 40 as 64-bit: " << safe << ", name: " << goodName() << '\n';
}
