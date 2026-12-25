# Day 084 · Error Handling without Exceptions: optional, variant, any and expected

_Error Handling_

## Alternatives
| Tool | Use when |
|------|----------|
| error codes / `bool` + out-parameter | C-style APIs, `std::error_code` |
| `std::optional<T>` (C++17) | "maybe a value", no reason needed |
| `std::variant<A, B, ...>` (C++17) | a value that is one of several types (type-safe union) |
| `std::any` (C++17) | any type at all (rare; type checked at run time) |
| `std::expected<T, E>` (C++23) | a value **or** an error explaining why |
- `optional`: `has_value()`, `value()`, `value_or(d)`, `*opt`, `std::nullopt`; C++23 adds `and_then`, `transform`, `or_else`.
- `variant`: `std::get<T>`, `std::get_if<T>`, `std::holds_alternative<T>`, `std::visit`, `index()`.
- `expected`: `if (r) *r else r.error()`, `std::unexpected(e)`, `and_then`, `transform`, `or_else`.
- Many projects (games, embedded) compile with exceptions disabled and use these instead.

## Examples

### Example 1: std::optional for values that may be missing  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <map>
#include <optional>
#include <string>

std::optional<double> findTariff(const std::map<std::string, double>& t, const std::string& category) {
    if (auto it = t.find(category); it != t.end()) return it->second;
    return std::nullopt;
}

std::optional<int> parsePositive(const std::string& s) {
    if (s.empty() || s.find_first_not_of("0123456789") != std::string::npos) return {};
    return std::stoi(s);
}

int main() {
    std::map<std::string, double> tariff{{"domestic", 4.5}, {"commercial", 7.8}};
    for (std::string c : {"domestic", "railway"}) {
        auto rate = findTariff(tariff, c);
        if (rate) std::cout << c << ": Rs " << *rate << " per unit\n";
        else std::cout << c << ": no tariff, using default " << rate.value_or(6.0) << '\n';
    }
    for (std::string s : {"250", "-4", "12a", ""})
        std::cout << '"' << s << "\" -> " << (parsePositive(s) ? std::to_string(*parsePositive(s)) : std::string("invalid")) << '\n';
}
```

### Example 2: std::variant and std::visit: one of several types, safely  ([`example_2.cpp`](example_2.cpp))

```cpp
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
```

### Example 3: std::expected (C++23): a value or the reason it failed  ([`example_3.cpp`](example_3.cpp))

```cpp
// Std: c++23
#include <expected>
#include <iostream>
#include <string>

enum class ParseError { Empty, NotANumber, OutOfRange };

std::string toText(ParseError e) {
    switch (e) {
        case ParseError::Empty: return "empty input";
        case ParseError::NotANumber: return "not a number";
        case ParseError::OutOfRange: return "out of range";
    }
    return "?";
}

std::expected<double, ParseError> parseVoltage(const std::string& s) {
    if (s.empty()) return std::unexpected(ParseError::Empty);
    try {
        std::size_t used = 0;
        double v = std::stod(s, &used);
        if (used != s.size()) return std::unexpected(ParseError::NotANumber);
        if (v < 0 || v > 1000) return std::unexpected(ParseError::OutOfRange);
        return v;
    } catch (const std::exception&) {
        return std::unexpected(ParseError::NotANumber);
    }
}

std::expected<double, ParseError> toKilovolts(double v) { return v / 1000.0; }

int main() {
    for (std::string s : {"230", "", "abc", "11000", "415.5"}) {
        auto r = parseVoltage(s).and_then(toKilovolts).transform([](double kv) { return kv * 1.05; });   // chain steps
        if (r) std::cout << '"' << s << "\" -> " << *r << " kV with 5% margin\n";
        else std::cout << '"' << s << "\" -> error: " << toText(r.error()) << '\n';
    }
}
```

### Example 4: std::any and std::error_code  ([`example_4.cpp`](example_4.cpp))

```cpp
#include <any>
#include <iostream>
#include <map>
#include <string>
#include <system_error>

std::error_code openPort(int port) {
    if (port < 1024) return std::make_error_code(std::errc::permission_denied);
    if (port > 65535) return std::make_error_code(std::errc::invalid_argument);
    return {};                                                  // success
}

int main() {
    std::map<std::string, std::any> settings{{"baud", 9600}, {"port", std::string("COM3")}, {"timeout", 1.5}, {"verbose", true}};
    for (const auto& [k, v] : settings) {
        std::cout << k << " = ";
        if (v.type() == typeid(int)) std::cout << std::any_cast<int>(v);
        else if (v.type() == typeid(double)) std::cout << std::any_cast<double>(v);
        else if (v.type() == typeid(std::string)) std::cout << std::any_cast<std::string>(v);
        else if (v.type() == typeid(bool)) std::cout << std::boolalpha << std::any_cast<bool>(v);
        std::cout << '\n';
    }
    for (int p : {80, 8080, 70000}) {
        auto ec = openPort(p);
        std::cout << "port " << p << ": " << (ec ? ec.message() : std::string("opened")) << '\n';
    }
}
```

## Practice

1. Write `std::optional<std::size_t> indexOf(const std::vector<int>&, int)`.
2. Model a shape as `std::variant<Circle, Rect, Triangle>` and compute areas with `std::visit`.
3. Rewrite a function that throws into one that returns `std::expected`.
4. Compare exceptions and `expected`: when would you pick each?

---

[⬅ Day 083](../Day-083-Exception-Safety-noexcept-and-RAII/README.md) · [🏠 Home](../README.md) · [Day 085 ➡](../Day-085-Text-Files-with-fstream/README.md)
