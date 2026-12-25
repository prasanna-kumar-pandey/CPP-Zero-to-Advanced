// Day 070 · STL Overview and Iterators
// Inserters and stream iterators
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <algorithm>
#include <iostream>
#include <iterator>
#include <set>
#include <sstream>
#include <vector>

int main() {
    std::istringstream in("230 231 229 255 230 262 228");
    std::vector<int> readings{std::istream_iterator<int>(in), std::istream_iterator<int>()};   // read all ints
    std::vector<int> high;
    std::copy_if(readings.begin(), readings.end(), std::back_inserter(high), [](int v) { return v > 250; });
    std::set<int> unique;
    std::copy(readings.begin(), readings.end(), std::inserter(unique, unique.end()));
    std::cout << "all: ";
    std::copy(readings.begin(), readings.end(), std::ostream_iterator<int>(std::cout, " "));
    std::cout << "\nhigh: ";
    std::copy(high.begin(), high.end(), std::ostream_iterator<int>(std::cout, " "));
    std::cout << "\nunique sorted: ";
    std::copy(unique.begin(), unique.end(), std::ostream_iterator<int>(std::cout, " "));
    std::cout << '\n';
}
