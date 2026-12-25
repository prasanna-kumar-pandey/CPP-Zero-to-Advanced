// Day 069 · CRTP, Static Polymorphism and Policy-Based Design
// CRTP mixins: comparison operators and an instance counter
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <string>

template <typename D>
struct Comparable {                                        // give < and == , get the rest
    friend bool operator>(const D& a, const D& b) { return b < a; }
    friend bool operator<=(const D& a, const D& b) { return !(b < a); }
    friend bool operator>=(const D& a, const D& b) { return !(a < b); }
    friend bool operator!=(const D& a, const D& b) { return !(a == b); }
};

template <typename D>
struct Counted {                                            // separate counter for every derived class
    Counted() { ++count; }
    Counted(const Counted&) { ++count; }
    ~Counted() { --count; }
    inline static int count = 0;
};

struct Rating : Comparable<Rating>, Counted<Rating> {
    int kva;
    explicit Rating(int k) : kva(k) {}
    friend bool operator<(const Rating& a, const Rating& b) { return a.kva < b.kva; }
    friend bool operator==(const Rating& a, const Rating& b) { return a.kva == b.kva; }
};

struct Label : Counted<Label> { std::string text; };

int main() {
    Rating a(100), b(250), c(250);
    std::cout << std::boolalpha << (a < b) << ' ' << (b > a) << ' ' << (b >= c) << ' ' << (a != c) << '\n';
    Label l1, l2;
    std::cout << "Ratings alive " << Counted<Rating>::count << ", Labels alive " << Counted<Label>::count << '\n';
}
