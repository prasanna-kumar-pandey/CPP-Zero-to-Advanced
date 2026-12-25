// Day 055 · Move Semantics: rvalue References, std::move and the Rules of Five and Zero
// Writing move operations and watching them happen
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

class Samples {
public:
    explicit Samples(std::size_t n) : n_(n), data_(new double[n]{}) { std::cout << "  allocate " << n << '\n'; }
    ~Samples() { delete[] data_; }
    Samples(const Samples& o) : n_(o.n_), data_(new double[o.n_]) { std::copy(o.data_, o.data_ + n_, data_); std::cout << "  COPY " << n_ << '\n'; }
    Samples(Samples&& o) noexcept : n_(std::exchange(o.n_, 0)), data_(std::exchange(o.data_, nullptr)) { std::cout << "  move\n"; }
    Samples& operator=(Samples o) noexcept { std::swap(n_, o.n_); std::swap(data_, o.data_); return *this; }   // handles copy and move
    std::size_t size() const { return n_; }
private:
    std::size_t n_;
    double* data_;
};

Samples capture() { Samples s(1'000'000); return s; }      // NRVO or move, never a copy

int main() {
    std::cout << "return from a function:\n";
    Samples a = capture();
    std::cout << "std::move into a new object:\n";
    Samples b = std::move(a);
    std::cout << "a is now empty: size " << a.size() << ", b size " << b.size() << '\n';
    std::cout << "vector growth with a noexcept move constructor:\n";
    std::vector<Samples> v;
    v.emplace_back(10);
    v.emplace_back(20);                                  // reallocation moves the first element
}
