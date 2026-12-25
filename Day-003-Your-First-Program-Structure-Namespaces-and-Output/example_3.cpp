// Day 003 · Your First Program: Structure, Namespaces and Output
// using namespace std and the name-clash problem
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <algorithm>

namespace stats {
    int count(int a, int b) { return a + b; }     // same name as std::count
}

int main() {
    using namespace std;                          // ok in a small .cpp file, never in a header
    int data[] = {1, 2, 2, 3, 2};
    cout << "std::count of 2s: " << count(begin(data), end(data), 2) << '\n';
    cout << "stats::count(3, 4): " << stats::count(3, 4) << '\n';  // qualified name avoids confusion
    cout << "max(4, 9) = " << max(4, 9) << '\n';
}
