# Day 067 · Concepts and requires (C++20)

_Templates and Generic Programming_

## Constraining templates
Unconstrained templates give awful error messages when used with the wrong type. **Concepts** state the requirements:
```cpp
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template <Numeric T> T square(T x);          // or
T square(Numeric auto x);                    // or
template <typename T> requires Numeric<T> T square(T x);
```
## requires expressions
```cpp
template <typename T>
concept Meter = requires(T m) {
    { m.reading() } -> std::convertible_to<double>;
    m.id();
};
```
## Standard concepts (`<concepts>`, `<iterator>`, `<ranges>`)
`std::integral`, `std::floating_point`, `std::same_as`, `std::convertible_to`, `std::derived_from`, `std::invocable`, `std::predicate`, `std::totally_ordered`, `std::copyable`, `std::ranges::range`, `std::random_access_iterator`…

Concepts also select overloads: the most constrained matching function wins.

## Examples

### Example 1: Constraining functions with standard and custom concepts  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <concepts>
#include <iostream>
#include <string>

template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template <Numeric T>
T square(T x) { return x * x; }

auto halve(std::floating_point auto x) { return x / 2; }      // abbreviated syntax

template <typename T>
    requires std::totally_ordered<T>
const T& largest(const T& a, const T& b) { return a < b ? b : a; }

int main() {
    std::cout << square(7) << ' ' << square(1.5) << ' ' << halve(5.0) << '\n';
    std::cout << largest(std::string("apple"), std::string("pear")) << ' ' << largest(3, 9) << '\n';
    // square(std::string("x"));  error: the constraints are not satisfied (a short, readable message)
    // halve(5);                  error: int is not a floating_point
}
```

### Example 2: A custom concept with requires-expressions for "meter-like" types  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <concepts>
#include <iostream>
#include <string>
#include <vector>

template <typename T>
concept MeterLike = requires(const T& m) {
    { m.id() } -> std::convertible_to<std::string>;
    { m.kwh() } -> std::convertible_to<double>;
};

struct SmartMeter { std::string id() const { return "SM-1"; } double kwh() const { return 412.5; } };
struct OldMeter { std::string id() const { return "OLD-9"; } int kwh() const { return 98; } };
struct NotAMeter { double value() const { return 1; } };

template <MeterLike M>
double totalEnergy(const std::vector<M>& meters) {
    double s = 0;
    for (const auto& m : meters) s += m.kwh();
    return s;
}

template <MeterLike M>
void print(const M& m) { std::cout << m.id() << ": " << m.kwh() << " kWh\n"; }

int main() {
    print(SmartMeter{});
    print(OldMeter{});
    std::cout << "total " << totalEnergy(std::vector<SmartMeter>(3)) << '\n';
    static_assert(MeterLike<SmartMeter> && MeterLike<OldMeter> && !MeterLike<NotAMeter>);
    std::cout << "NotAMeter satisfies MeterLike? " << std::boolalpha << MeterLike<NotAMeter> << '\n';
}
```

### Example 3: Overload selection by concepts and a constrained class template  ([`example_3.cpp`](example_3.cpp))

```cpp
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
```

## Practice

1. Write a concept `Shape` requiring `area()` and `perimeter()`.
2. Constrain a `sum` function to ranges whose elements are numeric.
3. Write two overloads of `process`: one for containers, one for single values.
4. Compare the error message of a constrained and an unconstrained template.

---

[⬅ Day 066](../Day-066-Variadic-Templates-Fold-Expressions-and-Perfect-Forwarding/README.md) · [🏠 Home](../README.md) · [Day 068 ➡](../Day-068-Type-Traits-if-constexpr-decltype-and-SFINAE/README.md)
