// Day 034 · std::vector in Depth
// Iterator invalidation: a classic bug and its fixes
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <vector>

int main() {
    std::vector<int> readings{230, -1, 231, -1, -1, 229, 232};
    // BUG: for (auto it = readings.begin(); it != readings.end(); ++it) if (*it < 0) readings.erase(it);
    //      erase invalidates 'it', and ++it on an invalid iterator is undefined behaviour.
    for (auto it = readings.begin(); it != readings.end();) {
        if (*it < 0) it = readings.erase(it);       // erase returns the next valid iterator
        else ++it;
    }
    std::cout << "cleaned:";
    for (int x : readings) std::cout << ' ' << x;
    std::cout << '\n';

    std::vector<int> v{1, 2, 3};
    int& first = v[0];
    std::cout << "first = " << first << '\n';
    v.reserve(1000);                                // reallocation: 'first' now dangles
    std::cout << "after reserve, use v[0] again instead of the old reference: " << v[0] << '\n';
}
