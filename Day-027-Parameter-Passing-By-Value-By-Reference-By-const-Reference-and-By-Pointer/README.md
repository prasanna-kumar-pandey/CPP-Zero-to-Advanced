# Day 027 · Parameter Passing: By Value, By Reference, By const Reference and By Pointer

_Functions_

| Way | Syntax | Copies? | Can modify caller's object? | Use for |
|-----|--------|---------|-----------------------------|---------|
| by value | `void f(int x)` | yes | no | small types (int, double, small structs) |
| by reference | `void f(int& x)` | no | **yes** | "output" parameters, modifying arguments |
| by const reference | `void f(const std::string& s)` | no | no | large objects you only read |
| by pointer | `void f(int* p)` | no (copies the address) | yes | optional arguments (`nullptr`), C APIs |
| by rvalue reference | `void f(std::string&& s)` | no | takes ownership | move semantics (later) |

**Rule of thumb:** cheap to copy → by value; expensive and read-only → `const&`; must modify → `&`; may be absent → pointer or `std::optional`.

A reference is an **alias**: it must be initialized and can't be re-seated.

## Examples

### Example 1: Value vs reference vs pointer: the swap example  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>

void swapByValue(int a, int b) { int t = a; a = b; b = t; }             // swaps copies only
void swapByRef(int& a, int& b) { int t = a; a = b; b = t; }            // swaps the caller's variables
void swapByPtr(int* a, int* b) { if (!a || !b) return; int t = *a; *a = *b; *b = t; }

int main() {
    int x = 1, y = 2;
    swapByValue(x, y); std::cout << "by value:     x=" << x << " y=" << y << '\n';
    swapByRef(x, y);   std::cout << "by reference: x=" << x << " y=" << y << '\n';
    swapByPtr(&x, &y); std::cout << "by pointer (swaps back): x=" << x << " y=" << y << '\n';
    swapByPtr(&x, nullptr);
    std::cout << "pointer version safely ignores nullptr\n";

    int value = 10;
    int& alias = value;                    // a reference is another name for value
    alias = 99;
    std::cout << "value through alias: " << value << ", same address: " << (&alias == &value) << '\n';
}
```

### Example 2: const reference avoids copies of big objects  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <chrono>
#include <iostream>
#include <numeric>
#include <vector>

double sumByValue(std::vector<double> v) { return std::accumulate(v.begin(), v.end(), 0.0); }
double sumByConstRef(const std::vector<double>& v) { return std::accumulate(v.begin(), v.end(), 0.0); }
// void broken(const std::vector<double>& v) { v.push_back(1); }   error: v is const

int main() {
    std::vector<double> samples(2'000'000, 1.5);
    auto t0 = std::chrono::steady_clock::now();
    double a = 0, b = 0;
    for (int i = 0; i < 20; ++i) a += sumByValue(samples);          // copies 16 MB every call
    auto t1 = std::chrono::steady_clock::now();
    for (int i = 0; i < 20; ++i) b += sumByConstRef(samples);       // no copy
    auto t2 = std::chrono::steady_clock::now();
    std::cout << "same result: " << (a == b) << ", const& faster: " << ((t2 - t1) < (t1 - t0)) << '\n';
}
```

### Example 3: Output parameters and optional pointer parameters  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <cmath>
#include <iostream>

bool solveQuadratic(double a, double b, double c, double& x1, double& x2) {   // reference "out" parameters
    double d = b * b - 4 * a * c;
    if (a == 0 || d < 0) return false;
    x1 = (-b + std::sqrt(d)) / (2 * a);
    x2 = (-b - std::sqrt(d)) / (2 * a);
    return true;
}

double average(const double* data, int n, double* maxOut = nullptr) {          // optional output through a pointer
    double sum = 0, mx = data[0];
    for (int i = 0; i < n; ++i) { sum += data[i]; mx = std::max(mx, data[i]); }
    if (maxOut) *maxOut = mx;
    return sum / n;
}

int main() {
    double r1, r2;
    if (solveQuadratic(1, -5, 6, r1, r2)) std::cout << "roots " << r1 << ", " << r2 << '\n';
    if (!solveQuadratic(1, 0, 4, r1, r2)) std::cout << "x^2 + 4 = 0 has no real roots\n";
    double loads[] = {42.5, 58.0, 61.2, 39.9};
    std::cout << "average " << average(loads, 4) << '\n';
    double peak = 0;
    std::cout << "average " << average(loads, 4, &peak) << ", peak " << peak << '\n';
}
```

## Practice

1. Write `void normalise(std::vector<double>& v)` that scales values so the maximum is 1.
2. Write `void minMax(const std::vector<int>& v, int& mn, int& mx)`.
3. When would you pass a `std::string` by value instead of by `const&`?
4. What happens if a function returns a reference to a local variable?

---

[⬅ Day 026](../Day-026-Functions-Declaration-Definition-and-Return-Values/README.md) · [🏠 Home](../README.md) · [Day 028 ➡](../Day-028-Default-Arguments-and-Function-Overloading/README.md)
