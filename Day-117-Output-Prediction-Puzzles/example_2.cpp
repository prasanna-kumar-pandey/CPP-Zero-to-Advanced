// Day 117 · Output Prediction Puzzles
// Puzzle set 2: integers, sizeof, unsigned comparisons and integer division
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <vector>

void f(int) { std::cout << "f(int)\n"; }
void f(double) { std::cout << "f(double)\n"; }
void f(int*) { std::cout << "f(int*)\n"; }
void g(const int (&arr)[5]) { std::cout << "inside g sizeof = " << sizeof(arr) << '\n'; }
void h(const int* arr) { std::cout << "inside h sizeof = " << sizeof(arr) << " (a pointer)\n"; }

int main() {
    std::cout << 7 / 2 << ' ' << -7 / 2 << ' ' << -7 % 3 << ' ' << 7.0 / 2 << '\n';    // Q1
    unsigned u = 1;
    int i = -1;
    std::cout << std::boolalpha << "(i < u) = " << (static_cast<long long>(i) < u) << " with care, ";
    std::cout << "but -1 < 1u is " << (static_cast<unsigned>(i) < u) << " because -1 converts to a huge unsigned\n";   // Q2
    std::vector<int> v;
    std::cout << "v.size() - 1 = " << v.size() - 1 << " (size_t wraps around)\n";         // Q3
    int arr[5] = {};
    std::cout << "sizeof(arr) = " << sizeof(arr) << '\n';
    g(arr);
    h(arr);                                                                                // Q4
    char c = 'A';
    std::cout << c + 1 << ' ' << static_cast<char>(c + 1) << '\n';                         // Q5: promotion to int
    f(5); f(5.0f); f(nullptr);                                                             // Q6
    short s1 = 30000, s2 = 30000;
    auto sum = s1 + s2;                                                                    // Q7: type and value?
    std::cout << "short + short = " << sum << " of size " << sizeof(sum) << " (int)\n";
}
