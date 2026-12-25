// Day 027 · Parameter Passing: By Value, By Reference, By const Reference and By Pointer
// const reference avoids copies of big objects
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <chrono>
#include <iostream>
#include <numeric>
#include <vector>

double sumByValue(std::vector<double> v) { return std::accumulate(v.begin(), v.end(), 0.0); }
double sumByConstRef(const std::vector<double>& v) { return std::accumulate(v.begin(), v.end(), 0.0); }
// void broken(const std::vector<double>& v) { v.push_back(1); }   error: v is const

int main() {
    std::vector<double> samples(2'000'000, 1.5);
    auto t0 = std::chrono::steady_clock::now();
    double a = 0, b = 0;
    for (int i = 0; i < 20; ++i) a += sumByValue(samples);          // copies 16 MB every call
    auto t1 = std::chrono::steady_clock::now();
    for (int i = 0; i < 20; ++i) b += sumByConstRef(samples);       // no copy
    auto t2 = std::chrono::steady_clock::now();
    std::cout << "same result: " << (a == b) << ", const& faster: " << ((t2 - t1) < (t1 - t0)) << '\n';
}
