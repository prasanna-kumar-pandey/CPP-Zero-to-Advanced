// Day 101 · Building a Thread Pool and Parallel Algorithms
// Parallel merge sort with std::async and a depth limit
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <algorithm>
#include <future>
#include <iostream>
#include <random>
#include <vector>

void parallelSort(std::vector<int>& v, std::size_t lo, std::size_t hi, int depth) {
    if (hi - lo < 10'000 || depth == 0) { std::sort(v.begin() + static_cast<long>(lo), v.begin() + static_cast<long>(hi)); return; }
    std::size_t mid = lo + (hi - lo) / 2;
    auto left = std::async(std::launch::async, parallelSort, std::ref(v), lo, mid, depth - 1);   // left half in another thread
    parallelSort(v, mid, hi, depth - 1);                                                          // right half here
    left.get();
    std::inplace_merge(v.begin() + static_cast<long>(lo), v.begin() + static_cast<long>(mid), v.begin() + static_cast<long>(hi));
}

int main() {
    std::mt19937 gen(5);
    std::vector<int> v(400'000);
    for (auto& x : v) x = static_cast<int>(gen() % 1'000'000);
    auto copy = v;
    parallelSort(v, 0, v.size(), 3);                     // at most 2^3 = 8 parallel pieces
    std::sort(copy.begin(), copy.end());
    std::cout << "sorted correctly: " << std::boolalpha << (v == copy) << ", first " << v.front() << ", last " << v.back() << '\n';
}
