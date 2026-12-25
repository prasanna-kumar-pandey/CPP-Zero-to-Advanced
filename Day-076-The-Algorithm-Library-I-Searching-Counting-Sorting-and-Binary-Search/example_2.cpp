// Day 076 · The Algorithm Library I: Searching, Counting, Sorting and Binary Search
// sort, stable_sort, partial_sort and nth_element
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Student { std::string name; int marks; };

int main() {
    std::vector<Student> s{{"Arjun", 78}, {"Bela", 92}, {"Charu", 78}, {"Dev", 85}, {"Esha", 92}, {"Farhan", 64}};
    std::stable_sort(s.begin(), s.end(), [](const Student& a, const Student& b) { return a.marks > b.marks; });
    std::cout << "stable sort by marks (ties keep input order):";
    for (const auto& x : s) std::cout << ' ' << x.name << '(' << x.marks << ')';
    std::vector<int> loads{42, 87, 15, 66, 93, 28, 71, 55, 39, 80};
    std::partial_sort(loads.begin(), loads.begin() + 3, loads.end(), std::greater<>());
    std::cout << "\ntop 3 loads: " << loads[0] << ' ' << loads[1] << ' ' << loads[2] << '\n';
    std::vector<int> data{42, 87, 15, 66, 93, 28, 71, 55, 39, 80, 12};
    auto mid = data.begin() + static_cast<long>(data.size() / 2);
    std::nth_element(data.begin(), mid, data.end());           // O(n): median without a full sort
    std::cout << "median " << *mid << ", sorted? " << std::boolalpha << std::is_sorted(data.begin(), data.end()) << '\n';
    std::ranges::sort(s, {}, &Student::name);                  // C++20 ranges with a projection
    std::cout << "by name:";
    for (const auto& x : s) std::cout << ' ' << x.name;
    std::cout << '\n';
}
