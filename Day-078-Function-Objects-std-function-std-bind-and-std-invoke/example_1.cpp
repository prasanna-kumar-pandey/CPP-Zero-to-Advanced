// Day 078 · Function Objects, std::function, std::bind and std::invoke
// Function objects with state and standard functors
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <algorithm>
#include <functional>
#include <iostream>
#include <numeric>
#include <vector>

class OutOfBand {                                   // a function object remembers its configuration
public:
    OutOfBand(double nominal, double tolerance) : lo_(nominal * (1 - tolerance)), hi_(nominal * (1 + tolerance)) {}
    bool operator()(double v) { bool bad = v < lo_ || v > hi_; seen_ += bad; return bad; }
    int seen() const { return seen_; }
private:
    double lo_, hi_;
    int seen_ = 0;
};

int main() {
    std::vector<double> v{229.5, 255.1, 231.0, 198.4, 262.4, 230.2};
    OutOfBand check(230, 0.10);
    auto n = std::count_if(v.begin(), v.end(), std::ref(check));    // std::ref: use our object, not a copy
    std::cout << n << " readings out of band, functor counted " << check.seen() << '\n';
    std::vector<int> a{5, 2, 9, 1};
    std::sort(a.begin(), a.end(), std::greater<>());
    std::cout << "descending " << a[0] << ' ' << a[1] << ' ' << a[2] << ' ' << a[3] << '\n';
    std::cout << "product " << std::accumulate(a.begin(), a.end(), 1, std::multiplies<>()) << '\n';
    std::vector<int> neg(a.size());
    std::transform(a.begin(), a.end(), neg.begin(), std::negate<>());
    std::cout << "negated first " << neg[0] << '\n';
}
