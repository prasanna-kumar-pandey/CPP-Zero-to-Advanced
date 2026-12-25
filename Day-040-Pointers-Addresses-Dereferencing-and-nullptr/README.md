# Day 040 · Pointers: Addresses, Dereferencing and nullptr

_Pointers and Memory_

## A pointer holds an address
```cpp
int x = 42;
int* p = &x;        // & = address-of
*p = 50;            // * = dereference: x is now 50
int* none = nullptr;   // points to nothing (C++11; don't use NULL or 0)
```
- Dereferencing `nullptr` or an uninitialized pointer = undefined behaviour (usually a crash).
- `p->member` is `(*p).member`.
- Pointer to const vs const pointer:
  - `const int* p` — can't change the value through p
  - `int* const p` — p itself can't point elsewhere
  - `const int* const p` — both

## Pointers in modern C++
Raw pointers are for **observing** (non-owning) access and C APIs. **Ownership** is expressed with smart pointers and containers (later today and tomorrow).

## Examples

### Example 1: Address-of, dereference and pointer to pointer  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>

int main() {
    int voltage = 230;
    int* p = &voltage;
    std::cout << "voltage = " << voltage << ", address = " << static_cast<void*>(&voltage) << '\n';
    std::cout << "p = " << static_cast<void*>(p) << ", *p = " << *p << ", sizeof(p) = " << sizeof(p) << '\n';
    *p = 240;
    std::cout << "after *p = 240, voltage = " << voltage << '\n';
    int** pp = &p;
    **pp = 250;
    std::cout << "through a pointer to pointer: " << voltage << '\n';
    int* nothing = nullptr;
    if (nothing == nullptr) std::cout << "always check before dereferencing a pointer that may be null\n";
}
```

### Example 2: const and pointers  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>

int main() {
    int a = 1, b = 2;
    const int* readOnly = &a;       // value can't change through it
    // *readOnly = 5;               error
    readOnly = &b;                  // but it can point elsewhere
    int* const fixed = &a;          // can't point elsewhere
    *fixed = 10;                    // but can change the value
    // fixed = &b;                  error
    const int* const both = &b;
    std::cout << *readOnly << ' ' << a << ' ' << *both << '\n';
    std::cout << "read declarations right to left: 'fixed is a const pointer to int'\n";
}
```

### Example 3: Pointers to struct members and the arrow operator  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <string>
#include <vector>

struct Meter {
    std::string id;
    double kwh;
};

Meter* findMeter(std::vector<Meter>& meters, const std::string& id) {     // returns a non-owning pointer, or nullptr
    for (auto& m : meters) if (m.id == id) return &m;
    return nullptr;
}

int main() {
    std::vector<Meter> meters{{"EM-1", 120.5}, {"EM-2", 98.0}};
    if (Meter* m = findMeter(meters, "EM-2")) {
        m->kwh += 10;                                // same as (*m).kwh += 10
        std::cout << m->id << " now " << (*m).kwh << " kWh\n";
    }
    if (!findMeter(meters, "EM-9")) std::cout << "EM-9 not found (nullptr)\n";
}
```

## Practice

1. Write `void increment(int* p)` and call it safely with `nullptr`.
2. Print the addresses of three local variables. Are they close to each other?
3. Explain `const char* const name`.
4. What does `int* p; *p = 5;` do?

---

[⬅ Day 039](../Day-039-Classic-String-Problems/README.md) · [🏠 Home](../README.md) · [Day 041 ➡](../Day-041-Pointer-Arithmetic-Arrays-and-C-Strings/README.md)
