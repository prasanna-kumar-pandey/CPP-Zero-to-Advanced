# Day 043 · Dynamic Memory: Stack vs Heap, new and delete

_Pointers and Memory_

## Memory regions
| Region | What lives there | Lifetime |
|--------|------------------|----------|
| stack | local variables, function frames | until the block ends (automatic) |
| heap (free store) | objects created with `new` | until `delete` |
| static | globals, static locals | whole program |

## new and delete
```cpp
int* p = new int(42);       delete p;
double* a = new double[n];  delete[] a;      // arrays need delete[]
```
Rules: every `new` needs exactly one matching `delete` (`new[]` ↔ `delete[]`). Mistakes: **leak** (never deleted), **double delete**, **use after free**, **mismatched delete**.

## Modern guideline
You almost never write `new`/`delete` yourself: use `std::vector`, `std::string`, `std::make_unique`, `std::make_shared`. They delete automatically (RAII).

## Examples

### Example 1: Stack vs heap allocation  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>

struct Transformer {
    double ratingKva;
    explicit Transformer(double r) : ratingKva(r) { std::cout << "  constructed " << r << " kVA\n"; }
    ~Transformer() { std::cout << "  destroyed " << ratingKva << " kVA\n"; }
};

int main() {
    std::cout << "block begins\n";
    {
        Transformer onStack(100);                    // destroyed automatically at the end of the block
        Transformer* onHeap = new Transformer(250);  // lives until delete
        std::cout << "  using both: " << onStack.ratingKva + onHeap->ratingKva << " kVA\n";
        delete onHeap;                               // forget this and the memory leaks
    }
    std::cout << "block ended\n";
    int n = 5;
    double* readings = new double[static_cast<std::size_t>(n)]{230, 231, 229, 232, 230};   // size known only at run time
    double sum = 0;
    for (int i = 0; i < n; ++i) sum += readings[i];
    std::cout << "average " << sum / n << '\n';
    delete[] readings;                               // arrays: delete[]
}
```

### Example 2: A hand-written dynamic array (to understand what std::vector does)  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <algorithm>
#include <iostream>

class IntArray {
public:
    IntArray() = default;
    ~IntArray() { delete[] data_; }
    IntArray(const IntArray&) = delete;              // copying is disabled to keep the example short
    IntArray& operator=(const IntArray&) = delete;

    void push_back(int x) {
        if (size_ == cap_) {
            std::size_t newCap = cap_ == 0 ? 2 : cap_ * 2;
            int* bigger = new int[newCap];
            std::copy(data_, data_ + size_, bigger);
            delete[] data_;
            data_ = bigger;
            cap_ = newCap;
            std::cout << "  grew to capacity " << cap_ << '\n';
        }
        data_[size_++] = x;
    }
    int operator[](std::size_t i) const { return data_[i]; }
    std::size_t size() const { return size_; }

private:
    int* data_ = nullptr;
    std::size_t size_ = 0, cap_ = 0;
};

int main() {
    IntArray a;
    for (int i = 1; i <= 9; ++i) a.push_back(i * i);
    std::cout << "elements:";
    for (std::size_t i = 0; i < a.size(); ++i) std::cout << ' ' << a[i];
    std::cout << "\n(the destructor frees the memory automatically)\n";
}
```

### Example 3: Common memory bugs (shown safely, the dangerous lines are commented)  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <memory>
#include <vector>

int main() {
    // 1. leak:            int* p = new int(5);  ... no delete
    // 2. double delete:   delete p; delete p;
    // 3. use after free:  delete p; std::cout << *p;
    // 4. mismatch:        int* a = new int[10]; delete a;      (must be delete[])
    // 5. dangling:        int* q; { int x = 5; q = &x; }  *q = 1;
    // Build with  -fsanitize=address  and AddressSanitizer reports every one of these.

    auto p = std::make_unique<int>(5);              // the modern versions free themselves
    std::vector<int> a(10, 0);
    std::cout << "*p = " << *p << ", a.size() = " << a.size() << '\n';
    int* raw = new int(7);
    delete raw;
    raw = nullptr;                                  // if you must use raw pointers, null them after delete
    delete raw;                                     // deleting nullptr is safe (does nothing)
    std::cout << "no leaks, no double frees\n";
}
```

## Practice

1. Allocate a 2D array with `new` and free it correctly.
2. Run a program with a leak under `-fsanitize=address` and read the report.
3. Rewrite the IntArray class with `std::unique_ptr<int[]>`.
4. Why does `delete[]` exist separately from `delete`?

---

[⬅ Day 042](../Day-042-References-vs-Pointers-and-Function-Pointers/README.md) · [🏠 Home](../README.md) · [Day 044 ➡](../Day-044-RAII-and-Smart-Pointers-unique-ptr/README.md)
