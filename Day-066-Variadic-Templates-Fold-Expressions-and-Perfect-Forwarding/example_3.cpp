// Day 066 · Variadic Templates, Fold Expressions and Perfect Forwarding
// Perfect forwarding: a factory that builds objects without extra copies
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

struct Device {
    std::string name;
    double kw;
    Device(std::string n, double k) : name(std::move(n)), kw(k) { std::cout << "  construct " << name << '\n'; }
    Device(const Device& o) : name(o.name), kw(o.kw) { std::cout << "  COPY " << name << '\n'; }
    Device(Device&& o) noexcept : name(std::move(o.name)), kw(o.kw) { std::cout << "  move\n"; }
};

template <typename T, typename... Args>
std::unique_ptr<T> create(Args&&... args) {                          // like std::make_unique
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

template <typename T>
void show(T&& x) {
    if constexpr (std::is_lvalue_reference_v<T>) std::cout << "  got an lvalue\n";
    else std::cout << "  got an rvalue\n";
    (void)x;
}

int main() {
    auto d = create<Device>("inverter", 5.0);
    std::vector<Device> v;
    v.reserve(2);
    v.emplace_back("battery", 10.0);                                  // forwards to the constructor: no copy
    v.push_back(Device("panel", 0.54));                               // constructs a temporary, then moves it
    std::string n = "x";
    show(n);
    show(std::string("y"));
    show(std::move(n));
}
