# Day 046 · Memory Layout, Alignment and Debugging Memory Errors

_Pointers and Memory_

## Object layout
- Members are stored in declaration order with **padding** for alignment: `sizeof(struct)` can be larger than the sum of its members. Order members from largest to smallest to reduce padding.
- `alignof(T)`, `alignas(64)` (e.g. avoid false sharing between threads), `offsetof`.

## Tools for memory bugs
| Tool | Finds |
|------|-------|
| `-fsanitize=address` (ASan) | out-of-bounds, use-after-free, double free, leaks |
| `-fsanitize=undefined` (UBSan) | signed overflow, bad shifts, null dereference, misaligned access |
| `-fsanitize=thread` (TSan) | data races |
| Valgrind (`valgrind --leak-check=full ./app`) | leaks, invalid reads (Linux) |
| `-D_GLIBCXX_ASSERTIONS` | bounds checks inside std containers |
Every program in this course is tested with ASan + UBSan.

## Examples

### Example 1: sizeof, padding and member ordering  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <cstddef>
#include <iostream>

struct Bad {           // 1 + (7 padding) + 8 + 1 + (3 padding) + 4 + (pad to 8) = 24
    char flag;
    double value;
    char phase;
    int count;
};

struct Good {          // 8 + 4 + 1 + 1 + (2 padding) = 16
    double value;
    int count;
    char flag;
    char phase;
};

struct alignas(64) CacheLine { int counter; };    // one per cache line: no false sharing

int main() {
    std::cout << "sizeof(Bad) = " << sizeof(Bad) << ", sizeof(Good) = " << sizeof(Good) << '\n';
    std::cout << "offsets in Bad: flag " << offsetof(Bad, flag) << ", value " << offsetof(Bad, value) << ", phase " << offsetof(Bad, phase) << ", count " << offsetof(Bad, count) << '\n';
    std::cout << "alignof(double) = " << alignof(double) << ", sizeof(CacheLine) = " << sizeof(CacheLine) << '\n';
    std::cout << "an array of 1 million Bad uses " << sizeof(Bad) * 1'000'000 / 1024 << " KB, Good uses " << sizeof(Good) * 1'000'000 / 1024 << " KB\n";
}
```

### Example 2: Where variables live: printing addresses of each region  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <cstdint>
#include <iostream>
#include <memory>

int globalCounter = 1;                     // static storage

int main() {
    int local = 2;                         // stack
    static int staticLocal = 3;            // static storage
    auto heap = std::make_unique<int>(4);  // heap
    auto addr = [](const void* p) { return reinterpret_cast<std::uintptr_t>(p); };
    std::cout << std::hex;
    std::cout << "global      at 0x" << addr(&globalCounter) << '\n';
    std::cout << "static local at 0x" << addr(&staticLocal) << " (close to the global)\n";
    std::cout << "heap object at 0x" << addr(heap.get()) << '\n';
    std::cout << "stack local at 0x" << addr(&local) << " (usually a very high address)\n" << std::dec;
    std::cout << "values: " << globalCounter + local + staticLocal + *heap << '\n';
}
```

### Example 3: What the sanitizers would catch (bugs kept commented out)  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <climits>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> v{1, 2, 3};
    // v[3] = 4;                         ASan: heap-buffer-overflow (vector storage is on the heap)
    // int x = INT_MAX; x += 1;          UBSan: signed integer overflow
    // int* p = new int; delete p; *p;   ASan: heap-use-after-free
    // int s = 1 << 40;                  UBSan: shift exponent too large
    std::cout << "safe version: v.at(2) = " << v.at(2) << ", INT_MAX = " << INT_MAX << '\n';
    std::cout << "compile your own experiments with:\n  g++ -std=c++20 -g -fsanitize=address,undefined bug.cpp -o bug && ./bug\n";
}
```

## Practice

1. Reorder the members of a struct to make it as small as possible.
2. Write a program with a heap overflow and read the AddressSanitizer report.
3. Run a leaking program under Valgrind.
4. Why does `alignas(64)` help multithreaded counters?

---

[⬅ Day 045](../Day-045-shared-ptr-weak-ptr-and-Choosing-Ownership/README.md) · [🏠 Home](../README.md) · [Day 047 ➡](../Day-047-Classes-and-Objects-struct-vs-class-Members-and-Access/README.md)
