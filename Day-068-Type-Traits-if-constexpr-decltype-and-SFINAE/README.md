# Day 068 · Type Traits, if constexpr, decltype and SFINAE

_Templates and Generic Programming_

## `<type_traits>`
Compile-time questions and transformations about types:
`std::is_integral_v<T>`, `is_floating_point_v`, `is_pointer_v`, `is_same_v<A, B>`, `is_base_of_v`, `is_trivially_copyable_v`, `remove_reference_t<T>`, `decay_t<T>`, `conditional_t<cond, A, B>`, `add_const_t`, `underlying_type_t<Enum>`.

## if constexpr (C++17)
Branches are chosen at compile time; the discarded branch is not instantiated — so it may contain code invalid for that type.

## decltype and declval
`decltype(expr)` gives the type of an expression; `std::declval<T>()` pretends to have a `T` in unevaluated contexts.

## SFINAE (before concepts)
"Substitution failure is not an error": an invalid template substitution removes that overload. Old code uses `std::enable_if_t<cond, int> = 0`; new code uses concepts.

## Examples

### Example 1: Type traits and if constexpr  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <string>
#include <type_traits>
#include <vector>

template <typename T>
std::string kind() {
    if constexpr (std::is_integral_v<T>) return std::is_signed_v<T> ? "signed integer" : "unsigned integer";
    else if constexpr (std::is_floating_point_v<T>) return "floating point";
    else if constexpr (std::is_pointer_v<T>) return "pointer";
    else return "class or other type";
}

template <typename T>
std::string toText(const T& x) {
    if constexpr (std::is_arithmetic_v<T>) return std::to_string(x);   // invalid for strings, but never instantiated for them
    else if constexpr (std::is_same_v<T, std::string>) return '"' + x + '"';
    else return "[" + std::to_string(x.size()) + " elements]";
}

int main() {
    std::cout << kind<int>() << ", " << kind<unsigned char>() << ", " << kind<double>() << ", " << kind<int*>() << ", " << kind<std::string>() << '\n';
    std::cout << toText(42) << ' ' << toText(2.5) << ' ' << toText(std::string("ok")) << ' ' << toText(std::vector<int>(4)) << '\n';
    std::cout << std::boolalpha << "int is trivially copyable: " << std::is_trivially_copyable_v<int> << ", string: " << std::is_trivially_copyable_v<std::string> << '\n';
}
```

### Example 2: decltype, declval and type transformations  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <cstdint>
#include <iostream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

struct Sensor { double read() const { return 21.5; } };

template <typename T>
using ReadResult = decltype(std::declval<const T&>().read());     // the type read() returns, without creating a T

enum class Phase : unsigned char { R, Y, B };

int main() {
    int x = 5;
    int& rx = x;
    decltype(x) a = 1;          // int
    decltype(rx) b = x;         // int&
    decltype((x)) c = x;        // int& (parentheses make it an lvalue expression)
    b = 7; c = 8;
    std::cout << "x = " << x << " (changed through the references), a = " << a << '\n';
    std::cout << std::boolalpha;
    std::cout << "ReadResult<Sensor> is double: " << std::is_same_v<ReadResult<Sensor>, double> << '\n';
    std::cout << "decay_t<const int&> is int: " << std::is_same_v<std::decay_t<const int&>, int> << '\n';
    std::cout << "underlying type of Phase is unsigned char: " << std::is_same_v<std::underlying_type_t<Phase>, unsigned char> << '\n';
    using Index = std::conditional_t<(sizeof(void*) == 8), std::uint64_t, std::uint32_t>;
    std::cout << "Index is " << sizeof(Index) * 8 << " bits\n";
    std::vector<std::string> names{"a"};
    using Elem = std::remove_cvref_t<decltype(names[0])>;
    std::cout << "element type is std::string: " << std::is_same_v<Elem, std::string> << '\n';
}
```

### Example 3: SFINAE with enable_if (old style) next to the concept version  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <string>
#include <type_traits>

template <typename T, std::enable_if_t<std::is_integral_v<T>, int> = 0>      // C++11/14/17 style
std::string parity(T x) { return x % 2 == 0 ? "even" : "odd"; }

template <typename T>
auto hasSize(const T& t, int) -> decltype(t.size(), true) { return true; }   // chosen only if t.size() compiles
template <typename T>
bool hasSize(const T&, long) { return false; }                               // fallback

template <std::integral T>                                                    // C++20: same idea, readable
std::string parity20(T x) { return x % 2 == 0 ? "even" : "odd"; }

int main() {
    std::cout << parity(7) << ' ' << parity(10L) << ' ' << parity20(4) << '\n';
    // parity(2.5);   error: no matching function (the template was removed by SFINAE)
    std::cout << std::boolalpha << "string has size(): " << hasSize(std::string("x"), 0) << ", int has size(): " << hasSize(5, 0) << '\n';
}
```

## Practice

1. Write `template <typename T> void info()` that prints the size and signedness of numeric types.
2. Use `if constexpr` to serialise ints, doubles, strings and vectors differently.
3. Write a trait `IsVector<T>` with partial specialization.
4. Rewrite an `enable_if` function with a concept.

---

[⬅ Day 067](../Day-067-Concepts-and-requires-C-20/README.md) · [🏠 Home](../README.md) · [Day 069 ➡](../Day-069-CRTP-Static-Polymorphism-and-Policy-Based-Design/README.md)
