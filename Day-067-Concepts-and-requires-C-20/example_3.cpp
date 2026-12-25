// Day 067 · Concepts and requires (C++20)
// Overload selection by concepts and a constrained class template
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <concepts>
#include <iostream>
#include <string>
#include <vector>

void describe(std::integral auto x) { std::cout << x << " is an integer\n"; }
void describe(std::floating_point auto x) { std::cout << x << " is floating point\n"; }
template <typename T> requires requires(T t) { t.size(); }
void describe(const T& t) { std::cout << "something with size " << t.size() << '\n'; }

template <std::floating_point T>
class Measurement {
public:
    explicit Measurement(T v) : v_(v) {}
    T value() const { return v_; }
    template <std::invocable<T> F>
    auto apply(F f) const { return Measurement<decltype(f(v_))>(f(v_)); }
private:
    T v_;
};

int main() {
    describe(42);
    describe(3.14);
    describe(std::string("hello"));
    describe(std::vector<int>{1, 2, 3});
    Measurement<double> m(230.0);
    auto kv = m.apply([](double v) { return v / 1000; });
    std::cout << "230 V = " << kv.value() << " kV\n";
    // Measurement<int> bad(5);   error: int does not satisfy floating_point
}
