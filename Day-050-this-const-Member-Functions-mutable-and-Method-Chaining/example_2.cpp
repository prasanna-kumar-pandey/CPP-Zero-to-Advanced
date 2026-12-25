// Day 050 · this, const Member Functions, mutable and Method Chaining
// const correctness and const overloading
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <stdexcept>
#include <vector>

class Readings {
public:
    void add(double v) { data_.push_back(v); }
    double& at(std::size_t i) { check(i); return data_[i]; }             // for non-const objects: modifiable
    const double& at(std::size_t i) const { check(i); return data_[i]; } // for const objects: read only
    double average() const { double s = 0; for (double v : data_) s += v; return data_.empty() ? 0 : s / static_cast<double>(data_.size()); }
    std::size_t size() const { return data_.size(); }
private:
    void check(std::size_t i) const { if (i >= data_.size()) throw std::out_of_range("bad index"); }
    std::vector<double> data_;
};

void report(const Readings& r) {                  // const reference: only const functions allowed
    std::cout << "average " << r.average() << ", first " << r.at(0) << '\n';
    // r.add(5);   error: add is not const
}

int main() {
    Readings r;
    r.add(229.5); r.add(231.0); r.add(230.4);
    r.at(0) = 230.0;                              // non-const at
    report(r);
}
