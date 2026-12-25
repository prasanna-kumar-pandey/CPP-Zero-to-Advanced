// Day 084 · Error Handling without Exceptions: optional, variant, any and expected
// std::variant and std::visit: one of several types, safely
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <string>
#include <type_traits>
#include <variant>
#include <vector>

struct Ok { double kwh; };
struct Fault { int code; std::string text; };
struct Offline {};
using MeterState = std::variant<Ok, Fault, Offline>;

template <typename... Fs> struct Overloaded : Fs... { using Fs::operator()...; };   // the "overloaded" pattern

int main() {
    std::vector<MeterState> meters{Ok{412.5}, Fault{17, "phase loss"}, Offline{}, Ok{98.0}};
    for (const auto& m : meters) {
        std::visit(Overloaded{
            [](const Ok& o) { std::cout << "ok, " << o.kwh << " kWh\n"; },
            [](const Fault& f) { std::cout << "FAULT " << f.code << ": " << f.text << '\n'; },
            [](const Offline&) { std::cout << "offline\n"; },
        }, m);
    }
    std::variant<int, double, std::string> v = 42;
    std::cout << "index " << v.index() << ", holds int? " << std::boolalpha << std::holds_alternative<int>(v) << '\n';
    v = std::string("hello");
    if (auto* s = std::get_if<std::string>(&v)) std::cout << "now a string: " << *s << '\n';
    try { std::cout << std::get<double>(v); } catch (const std::bad_variant_access&) { std::cout << "get<double> on a string variant throws\n"; }
    std::visit([](const auto& x) { std::cout << "generic visitor sees a " << (std::is_same_v<std::decay_t<decltype(x)>, std::string> ? "string" : "number") << '\n'; }, v);
}
