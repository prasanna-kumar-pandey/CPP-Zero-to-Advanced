// Day 076 · The Algorithm Library I: Searching, Counting, Sorting and Binary Search
// find, count, all_of/any_of and min/max
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<double> v{229.5, 255.1, 231.0, 198.4, 262.4, 230.2, 241.7};
    auto it = std::find_if(v.begin(), v.end(), [](double x) { return x > 253; });
    std::cout << "first over-voltage " << *it << " at index " << it - v.begin() << '\n';
    std::cout << "count outside 207..253: " << std::count_if(v.begin(), v.end(), [](double x) { return x < 207 || x > 253; }) << '\n';
    std::cout << std::boolalpha << "all positive " << std::all_of(v.begin(), v.end(), [](double x) { return x > 0; })
              << ", any below 200 " << std::any_of(v.begin(), v.end(), [](double x) { return x < 200; })
              << ", none above 300 " << std::none_of(v.begin(), v.end(), [](double x) { return x > 300; }) << '\n';
    auto [mn, mx] = std::minmax_element(v.begin(), v.end());
    std::cout << "min " << *mn << ", max " << *mx << '\n';
    std::vector<int> a{1, 2, 3, 4}, b{1, 2, 9, 4};
    auto [pa, pb] = std::mismatch(a.begin(), a.end(), b.begin());
    std::cout << "first difference: " << *pa << " vs " << *pb << ", equal? " << std::equal(a.begin(), a.end(), b.begin()) << '\n';
}
