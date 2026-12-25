// Day 073 · Unordered Containers and Custom Hash Functions
// map vs unordered_map: a timing comparison and when order matters
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <chrono>
#include <iostream>
#include <map>
#include <random>
#include <unordered_map>

int main() {
    std::mt19937 gen(1);
    std::uniform_int_distribution<int> d(0, 10'000'000);
    std::map<int, int> ordered;
    std::unordered_map<int, int> hashed;
    hashed.reserve(200'000);
    for (int i = 0; i < 200'000; ++i) { int k = d(gen); ordered[k] = i; hashed[k] = i; }
    auto t0 = std::chrono::steady_clock::now();
    long long a = 0, b = 0;
    for (int i = 0; i < 200'000; ++i) a += ordered.count(i * 37);
    auto t1 = std::chrono::steady_clock::now();
    for (int i = 0; i < 200'000; ++i) b += hashed.count(i * 37);
    auto t2 = std::chrono::steady_clock::now();
    std::cout << "same answers: " << std::boolalpha << (a == b) << ", unordered_map lookups faster: " << ((t2 - t1) < (t1 - t0)) << '\n';
    std::cout << "but only std::map can give the smallest key directly: " << ordered.begin()->first << '\n';
}
