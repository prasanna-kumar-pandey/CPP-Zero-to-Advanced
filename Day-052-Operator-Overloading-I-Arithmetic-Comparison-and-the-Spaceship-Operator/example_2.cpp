// Day 052 · Operator Overloading I: Arithmetic, Comparison and the Spaceship Operator
// Defaulted comparisons with <=> and sorting user types
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <algorithm>
#include <compare>
#include <iostream>
#include <string>
#include <vector>

struct Version {
    int major, minor, patch;
    auto operator<=>(const Version&) const = default;    // compares major, then minor, then patch
    bool operator==(const Version&) const = default;
};

struct Student {
    std::string name;
    double cgpa;
    std::strong_ordering operator<=>(const Student& o) const {   // custom: higher CGPA first, then name
        if (cgpa != o.cgpa) return cgpa > o.cgpa ? std::strong_ordering::less : std::strong_ordering::greater;
        return name <=> o.name;
    }
    bool operator==(const Student& o) const { return name == o.name && cgpa == o.cgpa; }
};

int main() {
    std::vector<Version> vs{{1, 10, 0}, {1, 2, 9}, {2, 0, 0}, {1, 2, 10}};
    std::sort(vs.begin(), vs.end());
    for (const auto& v : vs) std::cout << v.major << '.' << v.minor << '.' << v.patch << "  ";
    std::cout << "\nlatest is 2.0.0? " << std::boolalpha << (*std::max_element(vs.begin(), vs.end()) == Version{2, 0, 0}) << '\n';
    std::vector<Student> st{{"Pooja", 8.9}, {"Qasim", 9.2}, {"Riya", 9.4}, {"Ujjwal", 8.9}};
    std::sort(st.begin(), st.end());
    for (const auto& s : st) std::cout << s.name << '(' << s.cgpa << ") ";
    std::cout << '\n';
}
