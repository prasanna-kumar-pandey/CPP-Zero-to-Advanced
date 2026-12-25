# Day 042 · References vs Pointers, and Function Pointers

_Pointers and Memory_

| | Reference `T&` | Pointer `T*` |
|--|----------------|--------------|
| must be initialized | yes | no |
| can be null | no | yes (`nullptr`) |
| can be re-seated | no | yes |
| syntax | like the object | `*p`, `p->` |
| arithmetic | no | yes |
Use references for parameters and aliases; pointers when "nothing" is possible or you need to re-point.

## Dangling references
Never return a reference or pointer to a local variable — it dies when the function returns.

## Function pointers
```cpp
double (*op)(double, double) = &add;   op(2, 3);
using BinaryOp = double (*)(double, double);
```
In modern C++ prefer `std::function` or templates with lambdas, but function pointers are still used for C callbacks and lookup tables.

## Examples

### Example 1: References are aliases, pointers are addresses  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <string>

std::string& longer(std::string& a, std::string& b) { return a.size() >= b.size() ? a : b; }   // returns an alias

// int& bad() { int local = 5; return local; }      // dangling: g++ warns "reference to local variable returned"

int main() {
    int x = 10, y = 20;
    int& r = x;
    r = y;                       // assigns y's VALUE to x; r still refers to x
    std::cout << "x = " << x << " (r cannot be re-seated)\n";
    int* p = &x;
    p = &y;                      // pointers can point elsewhere
    *p = 99;
    std::cout << "y = " << y << '\n';
    std::string a = "Ambala", b = "Kurukshetra";
    longer(a, b) += "!";         // modify whichever is longer through the returned reference
    std::cout << a << ' ' << b << '\n';
}
```

### Example 2: Function pointers and a dispatch table  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <array>
#include <iostream>
#include <string>

double add(double a, double b) { return a + b; }
double sub(double a, double b) { return a - b; }
double mul(double a, double b) { return a * b; }
double divide(double a, double b) { return b == 0 ? 0 : a / b; }

using BinaryOp = double (*)(double, double);

struct Command { char symbol; BinaryOp fn; };

double apply(BinaryOp op, double a, double b) { return op(a, b); }

int main() {
    std::array<Command, 4> table{{{'+', add}, {'-', sub}, {'*', mul}, {'/', divide}}};
    for (const auto& c : table) std::cout << "12 " << c.symbol << " 4 = " << apply(c.fn, 12, 4) << '\n';
    BinaryOp chosen = &mul;
    std::cout << "via a stored pointer: " << chosen(6, 7) << '\n';
}
```

### Example 3: Callbacks: function pointer vs std::function vs template  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <functional>
#include <iostream>
#include <vector>

void forEachReading(const std::vector<double>& v, void (*cb)(double)) { for (double x : v) cb(x); }
void forEachReadingF(const std::vector<double>& v, const std::function<void(double)>& cb) { for (double x : v) cb(x); }
template <typename F>
void forEachReadingT(const std::vector<double>& v, F cb) { for (double x : v) cb(x); }

void printIt(double x) { std::cout << x << ' '; }

int main() {
    std::vector<double> v{229.5, 255.1, 231.0};
    forEachReading(v, printIt);
    forEachReading(v, [](double x) { std::cout << '[' << x << "] "; });   // captureless lambdas convert to function pointers
    std::cout << '\n';
    int over = 0;
    forEachReadingF(v, [&over](double x) { over += x > 253; });           // capturing lambda needs std::function or a template
    forEachReadingT(v, [&over](double x) { over += x > 230; });
    std::cout << "counts: " << over << '\n';
}
```

## Practice

1. Write a menu that stores handler functions in an array of function pointers.
2. Pass a comparison function pointer to your own bubble sort.
3. Why can a capturing lambda not convert to a plain function pointer?
4. Find the dangling reference in a function and fix it.

---

[⬅ Day 041](../Day-041-Pointer-Arithmetic-Arrays-and-C-Strings/README.md) · [🏠 Home](../README.md) · [Day 043 ➡](../Day-043-Dynamic-Memory-Stack-vs-Heap-new-and-delete/README.md)
