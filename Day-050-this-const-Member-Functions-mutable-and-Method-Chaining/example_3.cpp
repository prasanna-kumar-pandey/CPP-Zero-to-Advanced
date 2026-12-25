// Day 050 · this, const Member Functions, mutable and Method Chaining
// mutable: caching an expensive result in a const function
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <cmath>
#include <iostream>
#include <vector>

class Signal {
public:
    explicit Signal(std::vector<double> samples) : samples_(std::move(samples)) {}
    double rms() const {
        if (!cached_) {
            ++computations_;
            double s = 0;
            for (double v : samples_) s += v * v;
            rms_ = std::sqrt(s / static_cast<double>(samples_.size()));
            cached_ = true;
        }
        return rms_;
    }
    int computations() const { return computations_; }
private:
    std::vector<double> samples_;
    mutable double rms_ = 0;          // logical constness: the observable state doesn't change
    mutable bool cached_ = false;
    mutable int computations_ = 0;
};

int main() {
    std::vector<double> s;
    for (int k = 0; k < 1000; ++k) s.push_back(325 * std::sin(2 * 3.14159265358979 * 50 * k / 10000.0));
    const Signal sig(s);
    for (int i = 0; i < 5; ++i) std::cout << sig.rms() << ' ';
    std::cout << "\ncomputed only " << sig.computations() << " time(s)\n";
}
