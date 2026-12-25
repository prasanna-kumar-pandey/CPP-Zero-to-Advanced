# Day 006 · Variables, Initialization and auto

_Basics_

## Declaring and initializing
```cpp
int a = 5;        // copy initialization
int b(5);         // direct initialization
int c{5};         // brace (uniform) initialization - C++11, preferred
int d{};          // value-initialized to 0
int e;            // UNINITIALIZED local: reading it is undefined behaviour!
```
**Brace initialization prevents narrowing**: `int x{3.7};` is a compile error, `int x = 3.7;` silently becomes 3.

## auto
`auto` lets the compiler deduce the type from the initializer: `auto n = 10;` (int), `auto pi = 3.14;` (double), `auto s = std::string{"hi"};`. Great for long type names (`auto it = myMap.begin();`). `auto` drops `const` and references unless you write `const auto&`.

## Scope and lifetime
A variable lives from its declaration to the end of its **block** `{}`. Inner blocks can **shadow** outer names (avoid it). Globals live for the whole program — avoid mutable globals.

## Examples

### Example 1: Ways to initialize and the danger of narrowing  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>

int main() {
    int a = 5;
    int b(6);
    int c{7};
    int d{};                   // zero
    double ratio{0.75};
    std::cout << a << ' ' << b << ' ' << c << ' ' << d << ' ' << ratio << '\n';

    int fromDouble = static_cast<int>(3.99);   // explicit conversion: 3
    // int bad{3.99};          error: narrowing conversion from double to int
    std::cout << "3.99 converted: " << fromDouble << '\n';

    unsigned char small = 200;
    small += 100;                               // wraps around (300 - 256)
    std::cout << "unsigned char 200 + 100 = " << static_cast<int>(small) << '\n';
}
```

### Example 2: auto and type deduction  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <map>
#include <string>
#include <typeinfo>
#include <vector>

int main() {
    auto count = 10;                 // int
    auto voltage = 230.5;            // double
    auto letter = 'R';               // char
    auto big = 10'000'000'000LL;     // long long
    auto name = std::string{"feeder-7"};
    std::cout << typeid(count).name() << ' ' << typeid(voltage).name() << ' ' << typeid(letter).name() << ' ' << typeid(big).name() << "  (compiler's short names)\n";

    std::map<std::string, std::vector<double>> readings{{"R", {230.1, 231.0}}, {"Y", {229.4}}};
    for (auto it = readings.begin(); it != readings.end(); ++it)       // much shorter than the full iterator type
        std::cout << it->first << " has " << it->second.size() << " readings\n";

    const auto& ref = name;          // keep const and reference explicitly
    std::cout << name << " via const auto& -> " << ref << '\n';
}
```

### Example 3: Scope, shadowing and lifetime  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>

int counter = 100;                       // global (avoid mutable globals in real code)

int main() {
    int x = 1;
    std::cout << "outer x = " << x << '\n';
    {
        int x = 2;                       // shadows the outer x (g++ -Wshadow warns about this)
        int y = 3;
        std::cout << "inner x = " << x << ", y = " << y << '\n';
    }
    // std::cout << y;                   error: y does not exist here
    std::cout << "outer x again = " << x << '\n';

    int counter = 5;                     // local hides the global
    std::cout << "local counter " << counter << ", global counter " << ::counter << '\n';

    for (int i = 0; i < 3; ++i) {
        int square = i * i;              // created and destroyed every iteration
        std::cout << "i=" << i << " square=" << square << '\n';
    }
}
```

## Practice

1. Declare variables for a student's name, roll number, CGPA and hostel status using brace initialization.
2. Try `int n{2.5};` and read the compiler error.
3. Use `auto` to store the result of `5 / 2`, `5 / 2.0` and `'a' + 1`. What types are they?
4. Why is reading an uninitialized local variable dangerous?

---

[⬅ Day 005](../Day-005-Building-Blocks-Tokens-Keywords-Identifiers-and-Naming-Conventions/README.md) · [🏠 Home](../README.md) · [Day 007 ➡](../Day-007-Fundamental-Data-Types-and-Their-Limits/README.md)
