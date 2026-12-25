// Day 060 · RTTI: dynamic_cast and typeid, and Alternatives with std::variant
// Event handling: virtual dispatch vs variant visitation
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <type_traits>
#include <memory>
#include <string>
#include <variant>
#include <vector>

struct Event { virtual ~Event() = default; virtual void handle() const = 0; };
struct Trip : Event { std::string breaker; explicit Trip(std::string b) : breaker(std::move(b)) {} void handle() const override { std::cout << "  [virtual] trip of " << breaker << '\n'; } };
struct Alarm : Event { int code; explicit Alarm(int c) : code(c) {} void handle() const override { std::cout << "  [virtual] alarm " << code << '\n'; } };

struct TripV { std::string breaker; };
struct AlarmV { int code; };
using EventV = std::variant<TripV, AlarmV>;

int main() {
    std::vector<std::unique_ptr<Event>> open;                      // open set: new event classes can be added anywhere
    open.push_back(std::make_unique<Trip>("CB-7"));
    open.push_back(std::make_unique<Alarm>(301));
    for (const auto& e : open) e->handle();

    std::vector<EventV> closed{TripV{"CB-9"}, AlarmV{415}};        // closed set: all types known, stored by value
    for (const auto& e : closed)
        std::visit([](const auto& ev) {
            using T = std::decay_t<decltype(ev)>;
            if constexpr (std::is_same_v<T, TripV>) std::cout << "  [variant] trip of " << ev.breaker << '\n';
            else std::cout << "  [variant] alarm " << ev.code << '\n';
        }, e);
}
