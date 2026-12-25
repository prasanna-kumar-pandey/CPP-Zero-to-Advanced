// Day 070 · STL Overview and Iterators
// Iterators: begin/end, reverse, next/prev and distance
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <iterator>
#include <list>
#include <vector>

int main() {
    std::vector<int> v{10, 20, 30, 40, 50};
    for (auto it = v.begin(); it != v.end(); ++it) std::cout << *it << ' ';
    std::cout << "| reverse: ";
    for (auto it = v.rbegin(); it != v.rend(); ++it) std::cout << *it << ' ';
    auto third = std::next(v.begin(), 2);
    std::cout << "\nthird " << *third << ", before it " << *std::prev(third) << ", distance to end " << std::distance(third, v.end()) << '\n';
    std::cout << "random access: v.begin()[4] = " << v.begin()[4] << ", end - begin = " << v.end() - v.begin() << '\n';

    std::list<int> l{1, 2, 3, 4};
    auto li = l.begin();
    std::advance(li, 2);                         // list iterators can only step one by one (bidirectional)
    std::cout << "list element 2: " << *li << '\n';
    for (auto it = v.cbegin(); it != v.cend(); ++it) { /* *it = 0; would not compile: const_iterator */ }
}
