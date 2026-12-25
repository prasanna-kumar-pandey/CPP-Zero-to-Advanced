// Day 075 · pair, tuple, Structured Bindings and std::tie
// pair and tuple basics
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <cmath>
#include <iostream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

std::tuple<double, double, double> powerTriangle(double v, double i, double pf) {
    double s = v * i;
    return {s * pf, s * std::sqrt(1 - pf * pf), s};
}

int main() {
    std::pair<std::string, int> roll{"Kavya", 101};
    auto p2 = std::make_pair(std::string("Lakshay"), 102);
    std::cout << roll.first << ' ' << roll.second << " | " << p2.first << ' ' << p2.second << " | less? " << std::boolalpha << (roll < p2) << '\n';
    auto t = powerTriangle(230, 10, 0.8);
    std::cout << "P " << std::get<0>(t) << ", Q " << std::get<1>(t) << ", S " << std::get<2>(t) << ", size " << std::tuple_size_v<decltype(t)> << '\n';
    std::tuple<std::string, int, double> rec{"EM-7", 3, 412.5};
    std::cout << "by type: " << std::get<std::string>(rec) << ' ' << std::get<double>(rec) << '\n';
    auto joined = std::tuple_cat(rec, std::make_tuple('R'));
    std::cout << "tuple_cat size " << std::tuple_size_v<decltype(joined)> << '\n';
}
