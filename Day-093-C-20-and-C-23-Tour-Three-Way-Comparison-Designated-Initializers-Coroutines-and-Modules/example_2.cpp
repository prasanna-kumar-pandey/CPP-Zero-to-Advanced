// Day 093 · C++20 and C++23 Tour: Three-Way Comparison, Designated Initializers, Coroutines and Modules
// A coroutine generator written from scratch
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <coroutine>
#include <exception>
#include <iostream>

template <typename T>
class Generator {
public:
    struct promise_type {
        T current{};
        Generator get_return_object() { return Generator{std::coroutine_handle<promise_type>::from_promise(*this)}; }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(T v) noexcept { current = v; return {}; }
        void return_void() noexcept {}
        void unhandled_exception() { std::terminate(); }
    };
    explicit Generator(std::coroutine_handle<promise_type> h) : h_(h) {}
    Generator(const Generator&) = delete;
    Generator(Generator&& o) noexcept : h_(o.h_) { o.h_ = {}; }
    ~Generator() { if (h_) h_.destroy(); }
    bool next() { h_.resume(); return !h_.done(); }            // run until the next co_yield
    T value() const { return h_.promise().current; }
private:
    std::coroutine_handle<promise_type> h_;
};

Generator<unsigned long long> fibonacci() {
    unsigned long long a = 0, b = 1;
    while (true) {
        co_yield a;                                            // suspend here and hand out a value
        auto t = a + b; a = b; b = t;
    }
}

Generator<double> rampProfile(double from, double to, double step) {
    for (double p = from; p <= to; p += step) co_yield p;      // a soft-start ramp for a motor drive
}

int main() {
    auto fib = fibonacci();
    for (int i = 0; i < 12 && fib.next(); ++i) std::cout << fib.value() << ' ';
    std::cout << '\n';
    auto ramp = rampProfile(0, 50, 12.5);
    while (ramp.next()) std::cout << "set speed " << ramp.value() << "%\n";
}
