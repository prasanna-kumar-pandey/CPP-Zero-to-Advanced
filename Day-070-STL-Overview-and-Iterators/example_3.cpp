// Day 070 · STL Overview and Iterators
// Writing your own iterator for a custom container
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <algorithm>
#include <iostream>
#include <iterator>
#include <numeric>

class Range {                                            // numbers from first to last with a step, like Python's range
public:
    Range(int first, int last, int step = 1) : first_(first), last_(last), step_(step) {}
    class iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = int;
        using difference_type = std::ptrdiff_t;
        using pointer = const int*;
        using reference = int;
        iterator() = default;
        iterator(int v, int step) : v_(v), step_(step) {}
        int operator*() const { return v_; }
        iterator& operator++() { v_ += step_; return *this; }
        iterator operator++(int) { auto t = *this; ++*this; return t; }
        bool operator==(const iterator& o) const { return v_ >= o.v_; }    // "past the end" check
    private:
        int v_ = 0, step_ = 1;
    };
    iterator begin() const { return {first_, step_}; }
    iterator end() const { return {last_, step_}; }
private:
    int first_, last_, step_;
};

int main() {
    for (int x : Range(0, 30, 5)) std::cout << x << ' ';
    Range r(1, 11);
    std::cout << "\nsum 1..10 = " << std::accumulate(r.begin(), r.end(), 0) << ", count of evens = " << std::count_if(r.begin(), r.end(), [](int x) { return x % 2 == 0; }) << '\n';
}
