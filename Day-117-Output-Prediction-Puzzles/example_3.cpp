// Day 117 · Output Prediction Puzzles
// Puzzle set 3: lambda captures, static locals, temporaries and copy elision
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <string>
#include <vector>

struct Noisy {
    std::string n;
    Noisy(std::string s) : n(std::move(s)) { std::cout << "ctor " << n << '\n'; }
    Noisy(const Noisy& o) : n(o.n + "-copy") { std::cout << "copy " << n << '\n'; }
    ~Noisy() { std::cout << "dtor " << n << '\n'; }
};

Noisy make(const std::string& s) { return Noisy(s); }

int counter() { static int c = 0; return ++c; }

int main() {
    int x = 10;
    auto byValue = [x] { return x; };
    auto byRef = [&x] { return x; };
    x = 20;
    std::cout << "byValue " << byValue() << ", byRef " << byRef() << '\n';     // Q1
    int a = counter();
    int b = counter();
    int c = counter();
    std::cout << "counter: " << a << b << c << '\n';                            // Q2
    std::cout << "-- make --\n";
    Noisy n = make("A");                                                         // Q3: how many copies? (none: guaranteed elision)
    std::cout << "-- temporary bound to const& --\n";
    const Noisy& tmp = Noisy("T");                                               // Q4: when is T destroyed? (end of main)
    std::cout << "-- vector --\n";
    std::vector<Noisy> v;
    v.reserve(2);
    v.push_back(n);                                                              // Q5: copies?
    std::cout << "-- end of main --\n";
    (void)tmp;
}
