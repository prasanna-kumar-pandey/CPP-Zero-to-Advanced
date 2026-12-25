// Day 075 · pair, tuple, Structured Bindings and std::tie
// std::tie, std::apply and tuple-based comparisons
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <algorithm>
#include <iostream>
#include <string>
#include <tuple>
#include <vector>

struct Student {
    std::string name;
    std::string branch;
    double cgpa;
};

double weightedScore(double theory, double lab, double project) { return 0.5 * theory + 0.3 * lab + 0.2 * project; }

int main() {
    int q, r;
    std::tie(q, r) = std::make_tuple(47 / 5, 47 % 5);             // assign to existing variables
    std::cout << "47 = 5 x " << q << " + " << r << '\n';
    auto marks = std::make_tuple(78.0, 90.0, 85.0);
    std::cout << "weighted score " << std::apply(weightedScore, marks) << '\n';   // unpack a tuple into a call
    std::vector<Student> list{{"Pooja", "EE", 8.9}, {"Qasim", "CS", 9.2}, {"Riya", "EE", 9.4}, {"Sahil", "CS", 9.2}};
    std::sort(list.begin(), list.end(), [](const Student& a, const Student& b) {
        return std::tie(a.branch, b.cgpa, a.name) < std::tie(b.branch, a.cgpa, b.name);   // branch asc, cgpa desc, name asc
    });
    for (const auto& s : list) std::cout << s.branch << ' ' << s.cgpa << ' ' << s.name << '\n';
}
