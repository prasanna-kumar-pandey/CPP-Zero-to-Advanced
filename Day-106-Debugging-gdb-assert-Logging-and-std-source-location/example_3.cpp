// Day 106 · Debugging: gdb, assert, Logging and std::source_location
// A buggy program to practise with gdb (and its fixed version)
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
// Practise: g++ -g -O0 example_3.cpp -o bug && gdb ./bug
//   (gdb) break averageOfPositive
//   (gdb) run
//   (gdb) next   (repeat)   print i   print sum   print count
//   (gdb) watch count
// The bug: the loop ran to i <= size(), reading one element past the end (ASan reports it at once).
// The version below is the fixed one; change '<' back to '<=' to see the bug.
#include <iostream>
#include <vector>

double averageOfPositive(const std::vector<double>& v) {
    double sum = 0;
    int count = 0;
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (v[i] > 0) { sum += v[i]; ++count; }
    }
    return count ? sum / count : 0;
}

int main() {
    std::vector<double> readings{12.5, -1, 14.0, 0, 13.5};
    std::cout << "average of positive readings: " << averageOfPositive(readings) << '\n';
}
