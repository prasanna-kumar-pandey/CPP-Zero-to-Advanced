// Day 112 · Sorting Algorithms Implemented as Templates
// Counting sort and radix sort for integers, and comparing speeds
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <algorithm>
#include <chrono>
#include <iostream>
#include <random>
#include <vector>

void countingSort(std::vector<int>& v, int maxValue) {           // values in 0..maxValue
    std::vector<int> count(static_cast<std::size_t>(maxValue) + 1);
    for (int x : v) ++count[static_cast<std::size_t>(x)];
    std::size_t k = 0;
    for (int value = 0; value <= maxValue; ++value)
        for (int c = 0; c < count[static_cast<std::size_t>(value)]; ++c) v[k++] = value;
}

void radixSort(std::vector<unsigned>& v) {                        // LSD radix, one byte at a time
    std::vector<unsigned> out(v.size());
    for (int shift = 0; shift < 32; shift += 8) {
        std::size_t count[257]{};
        for (unsigned x : v) ++count[((x >> shift) & 0xFF) + 1];
        for (int i = 0; i < 256; ++i) count[i + 1] += count[i];
        for (unsigned x : v) out[count[(x >> shift) & 0xFF]++] = x;
        v.swap(out);
    }
}

int main() {
    std::mt19937 gen(3);
    std::vector<int> marks(200'000);
    for (auto& m : marks) m = static_cast<int>(gen() % 101);       // exam marks 0..100
    auto check = marks;
    auto t0 = std::chrono::steady_clock::now();
    countingSort(marks, 100);
    auto t1 = std::chrono::steady_clock::now();
    std::sort(check.begin(), check.end());
    auto t2 = std::chrono::steady_clock::now();
    std::cout << std::boolalpha << "counting sort correct: " << (marks == check) << ", faster than std::sort for small ranges: " << ((t1 - t0) < (t2 - t1)) << '\n';
    std::vector<unsigned> ids(100'000);
    for (auto& x : ids) x = static_cast<unsigned>(gen());
    auto ids2 = ids;
    radixSort(ids);
    std::sort(ids2.begin(), ids2.end());
    std::cout << "radix sort correct: " << (ids == ids2) << '\n';
}
