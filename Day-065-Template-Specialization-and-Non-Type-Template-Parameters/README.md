# Day 065 · Template Specialization and Non-Type Template Parameters

_Templates and Generic Programming_

## Full specialization
Provide a special version for one type:
```cpp
template <typename T> struct TypeName { static const char* get() { return "unknown"; } };
template <> struct TypeName<int> { static const char* get() { return "int"; } };
```
## Partial specialization (class templates only)
`template <typename T> struct TypeName<T*> { ... };` — all pointer types. Function templates use overloading instead.

## Non-type template parameters
Values known at compile time: `std::array<int, 5>`, `template <int N> struct Fixed`, C++20 allows floating-point and literal class types (`template <double V>`).

## Compile-time computation
Templates + `constexpr` compute values while compiling (`Factorial<10>::value`), though plain `constexpr` functions are usually clearer today.

## Examples

### Example 1: Full and partial specialization  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <string>
#include <vector>

template <typename T> struct TypeName { static std::string get() { return "unknown type"; } };
template <> struct TypeName<int> { static std::string get() { return "int"; } };
template <> struct TypeName<double> { static std::string get() { return "double"; } };
template <> struct TypeName<std::string> { static std::string get() { return "std::string"; } };
template <typename T> struct TypeName<T*> { static std::string get() { return "pointer to " + TypeName<T>::get(); } };
template <typename T> struct TypeName<std::vector<T>> { static std::string get() { return "vector of " + TypeName<T>::get(); } };

int main() {
    std::cout << TypeName<int>::get() << '\n'
              << TypeName<double*>::get() << '\n'
              << TypeName<std::vector<std::string>>::get() << '\n'
              << TypeName<std::vector<int*>>::get() << '\n'
              << TypeName<char>::get() << '\n';
}
```

### Example 2: Non-type parameters: fixed-point numbers and compile-time units  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <cstdint>
#include <iostream>

template <int FractionBits>
class Fixed {                                          // fixed-point arithmetic as used on small microcontrollers
public:
    static Fixed from(double v) { Fixed f; f.raw_ = static_cast<std::int32_t>(v * (1 << FractionBits)); return f; }
    double value() const { return static_cast<double>(raw_) / (1 << FractionBits); }
    Fixed operator*(Fixed o) const { Fixed f; f.raw_ = static_cast<std::int32_t>((static_cast<std::int64_t>(raw_) * o.raw_) >> FractionBits); return f; }
    Fixed operator+(Fixed o) const { Fixed f; f.raw_ = raw_ + o.raw_; return f; }
private:
    std::int32_t raw_ = 0;
};

template <double Factor>
double convert(double v) { return v * Factor; }          // C++20: floating-point template argument

int main() {
    using Q16 = Fixed<16>;
    auto v = Q16::from(230.5), i = Q16::from(12.25);
    std::cout << "fixed-point P = " << (v * i).value() << " W (exact " << 230.5 * 12.25 << ")\n";
    auto coarse = Fixed<4>::from(3.14159);
    std::cout << "with only 4 fraction bits pi = " << coarse.value() << '\n';
    std::cout << "100 km = " << convert<0.621371>(100) << " miles, 5 kWh = " << convert<3.6>(5) << " MJ\n";
}
```

### Example 3: Compile-time computation with templates vs constexpr  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>

template <unsigned N> struct Factorial { static constexpr unsigned long long value = N * Factorial<N - 1>::value; };
template <> struct Factorial<0> { static constexpr unsigned long long value = 1; };     // the base case is a specialization

template <unsigned N> struct Fib { static constexpr unsigned long long value = Fib<N - 1>::value + Fib<N - 2>::value; };
template <> struct Fib<0> { static constexpr unsigned long long value = 0; };
template <> struct Fib<1> { static constexpr unsigned long long value = 1; };

constexpr unsigned long long factorial(unsigned n) { return n == 0 ? 1 : n * factorial(n - 1); }   // the modern way

int main() {
    static_assert(Factorial<10>::value == 3628800);
    static_assert(factorial(10) == Factorial<10>::value);
    std::cout << "20! = " << Factorial<20>::value << ", fib(80) = " << Fib<80>::value << " (computed by the compiler)\n";
}
```

## Practice

1. Specialize a `Printer<T>` for `bool` to print yes/no.
2. Write a `Vector<N>` template (N-dimensional vector) with a dot product.
3. Write a partial specialization for `std::pair<T, T>`.
4. Compute the 30th triangular number with a template at compile time.

---

[⬅ Day 064](../Day-064-Class-Templates-CTAD-and-Member-Templates/README.md) · [🏠 Home](../README.md) · [Day 066 ➡](../Day-066-Variadic-Templates-Fold-Expressions-and-Perfect-Forwarding/README.md)
