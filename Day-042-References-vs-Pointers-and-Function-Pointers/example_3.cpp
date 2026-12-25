// Day 042 · References vs Pointers, and Function Pointers
// Callbacks: function pointer vs std::function vs template
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <functional>
#include <iostream>
#include <vector>

void forEachReading(const std::vector<double>& v, void (*cb)(double)) { for (double x : v) cb(x); }
void forEachReadingF(const std::vector<double>& v, const std::function<void(double)>& cb) { for (double x : v) cb(x); }
template <typename F>
void forEachReadingT(const std::vector<double>& v, F cb) { for (double x : v) cb(x); }

void printIt(double x) { std::cout << x << ' '; }

int main() {
    std::vector<double> v{229.5, 255.1, 231.0};
    forEachReading(v, printIt);
    forEachReading(v, [](double x) { std::cout << '[' << x << "] "; });   // captureless lambdas convert to function pointers
    std::cout << '\n';
    int over = 0;
    forEachReadingF(v, [&over](double x) { over += x > 253; });           // capturing lambda needs std::function or a template
    forEachReadingT(v, [&over](double x) { over += x > 230; });
    std::cout << "counts: " << over << '\n';
}
