// Day 082 · The Exception Hierarchy and Custom Exceptions
// Catching by base class, bad_alloc, bad_cast and other library exceptions
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <any>
#include <functional>
#include <iostream>
#include <new>
#include <optional>
#include <typeinfo>
#include <vector>

struct Base { virtual ~Base() = default; };
struct Derived : Base {};

int main() {
    try { std::vector<int> v; v.reserve(v.max_size() + 1); }
    catch (const std::length_error& e) { std::cout << "length_error: requested size too large\n"; (void)e; }
    try { Base b; Derived& d = dynamic_cast<Derived&>(b); (void)d; }
    catch (const std::bad_cast&) { std::cout << "bad_cast: a Base is not a Derived\n"; }
    try { std::optional<int> none; std::cout << none.value(); }
    catch (const std::bad_optional_access&) { std::cout << "bad_optional_access: value() on an empty optional\n"; }
    try { std::any a = 3.5; std::cout << std::any_cast<int>(a); }
    catch (const std::bad_any_cast&) { std::cout << "bad_any_cast: it holds a double, not an int\n"; }
    try { std::function<void()> empty; empty(); }
    catch (const std::bad_function_call&) { std::cout << "bad_function_call: calling an empty std::function\n"; }
    try { throw std::overflow_error("counter overflow"); }
    catch (const std::exception& e) { std::cout << "caught through the base class: " << e.what() << '\n'; }
}
