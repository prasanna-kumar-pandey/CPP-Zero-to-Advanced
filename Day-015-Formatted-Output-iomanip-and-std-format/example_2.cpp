// Day 015 · Formatted Output: iomanip and std::format
// std::format: the modern way
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <format>
#include <iostream>
#include <numbers>
#include <string>

int main() {
    std::string name = "Transformer-T1";
    double load = 187.456;
    int alarms = 3;
    std::cout << std::format("[{:<16}] [{:>10.2f}] [{:^7}]\n", name, load, alarms);
    std::cout << std::format("pi {:.5f}, sci {:.3e}, zero pad {:08.2f}\n", std::numbers::pi, 0.000123, 3.5);
    std::cout << std::format("255 -> hex {:x}, {:#X}, bin {:b}, oct {:o}\n", 255, 255, 255, 255);
    std::cout << std::format("{0} + {0} = {1}, signed {2:+}\n", 21, 42, 7);
    std::cout << std::format("{:*^30}\n", " REPORT ");
    // std::format("{:d}", "text");   compile error: format strings are checked at compile time
}
