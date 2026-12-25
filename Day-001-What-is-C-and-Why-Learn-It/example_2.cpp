// Day 001 · What is C++ and Why Learn It
// C++ is a better C: the same task in C style and C++ style
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main() {
    // C style: fixed-size array, printf, manual loop
    int marksC[5] = {72, 88, 95, 61, 79};
    int best = marksC[0];
    for (int i = 1; i < 5; i++)
        if (marksC[i] > best) best = marksC[i];
    std::printf("C style   : best mark %d\n", best);

    // C++ style: vector, string, algorithms, range-for
    std::vector<int> marks{72, 88, 95, 61, 79};
    std::string name = "Prasanna";
    int bestCpp = *std::max_element(marks.begin(), marks.end());
    std::sort(marks.begin(), marks.end());
    std::cout << "C++ style : best mark " << bestCpp << ", sorted:";
    for (int m : marks) std::cout << ' ' << m;
    std::cout << "\n" << name << " has " << name.size() << " letters\n";
}
