// Day 116 · C++ Concept Questions with Code Proofs
// std::move is only a cast; references cannot be reseated; const and mutable
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <string>
#include <utility>

class Sensor {
public:
    double read() const { ++reads_; return 21.5; }             // const function may change a mutable member
    int reads() const { return reads_; }
private:
    mutable int reads_ = 0;
};

int main() {
    std::string a = "voltage";
    std::string&& r = std::move(a);                             // just a cast: nothing moved yet
    std::cout << "after std::move, a is still \"" << a << "\"\n";
    std::string b = std::move(r);                               // the move constructor moves here
    std::cout << "after constructing b: a = \"" << a << "\" (valid but unspecified, usually empty), b = \"" << b << "\"\n";
    int x = 1, y = 2;
    int& ref = x;
    ref = y;                                                    // assigns y's value to x; ref still refers to x
    std::cout << "x = " << x << ", y = " << y << ", &ref == &x: " << std::boolalpha << (&ref == &x) << '\n';
    const Sensor s;
    s.read(); s.read();
    std::cout << "const sensor read " << s.reads() << " times\n";
}
