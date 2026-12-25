# Day 034 · std::vector in Depth

_Arrays and Strings_

## The default container
```cpp
std::vector<int> v;               // empty
std::vector<int> v2(5);           // five zeros
std::vector<int> v3(5, 7);        // five 7s
std::vector<int> v4{1, 2, 3};     // initializer list
```
| Operation | Notes |
|-----------|-------|
| `push_back(x)` / `emplace_back(args)` | add at the end (amortised O(1)); emplace constructs in place |
| `pop_back()`, `back()`, `front()` | |
| `v[i]` / `v.at(i)` | unchecked / checked |
| `size()`, `empty()`, `clear()` | |
| `insert(it, x)`, `erase(it)` | O(n): elements shift |
| `reserve(n)`, `capacity()`, `shrink_to_fit()` | memory control |
| `resize(n)` | change the number of elements |
| `data()` | pointer to the contiguous storage |

## Growth and iterator invalidation
When `size` exceeds `capacity`, the vector allocates a bigger block (usually ×1.5 or ×2) and **moves** all elements. Pointers, references and iterators to elements become **invalid** after a reallocation (and after `insert`/`erase` at or before them). Use `reserve` when you know the size.

## Erasing by value
`std::erase(v, value)` and `std::erase_if(v, pred)` (C++20) — the old way was the erase–remove idiom.

## Examples

### Example 1: Creating, adding, accessing and removing  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <string>
#include <vector>

void print(const std::string& label, const std::vector<int>& v) {
    std::cout << label << ':';
    for (int x : v) std::cout << ' ' << x;
    std::cout << "  (size " << v.size() << ")\n";
}

int main() {
    std::vector<int> v{10, 20, 30};
    v.push_back(40);
    v.emplace_back(50);
    print("after push_back", v);
    v.insert(v.begin() + 1, 15);
    print("insert at 1", v);
    v.erase(v.begin() + 3);
    print("erase index 3", v);
    std::cout << "front " << v.front() << ", back " << v.back() << ", v[2] " << v[2] << '\n';
    v.pop_back();
    v.resize(7, -1);
    print("pop_back + resize(7, -1)", v);
    std::erase_if(v, [](int x) { return x < 0; });
    print("erase_if negatives", v);
    std::vector<std::vector<int>> nested(2, std::vector<int>(3, 0));
    nested[1][2] = 9;
    std::cout << "nested[1][2] = " << nested[1][2] << ", empty()? " << std::boolalpha << v.empty() << '\n';
}
```

### Example 2: Size vs capacity, reserve and reallocation  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <vector>

int main() {
    std::vector<int> v;
    std::size_t lastCap = 0;
    std::cout << "growth pattern of capacity:";
    for (int i = 0; i < 100; ++i) {
        v.push_back(i);
        if (v.capacity() != lastCap) { lastCap = v.capacity(); std::cout << ' ' << lastCap; }
    }
    std::cout << '\n';
    std::vector<int> r;
    r.reserve(100);                                  // one allocation up front
    const int* before = r.data();
    for (int i = 0; i < 100; ++i) r.push_back(i);
    std::cout << "with reserve: capacity " << r.capacity() << ", storage moved? " << std::boolalpha << (before != r.data()) << '\n';
    r.resize(10);
    std::cout << "after resize(10): size " << r.size() << ", capacity " << r.capacity();
    r.shrink_to_fit();
    std::cout << ", after shrink_to_fit capacity " << r.capacity() << '\n';
}
```

### Example 3: Iterator invalidation: a classic bug and its fixes  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <vector>

int main() {
    std::vector<int> readings{230, -1, 231, -1, -1, 229, 232};
    // BUG: for (auto it = readings.begin(); it != readings.end(); ++it) if (*it < 0) readings.erase(it);
    //      erase invalidates 'it', and ++it on an invalid iterator is undefined behaviour.
    for (auto it = readings.begin(); it != readings.end();) {
        if (*it < 0) it = readings.erase(it);       // erase returns the next valid iterator
        else ++it;
    }
    std::cout << "cleaned:";
    for (int x : readings) std::cout << ' ' << x;
    std::cout << '\n';

    std::vector<int> v{1, 2, 3};
    int& first = v[0];
    std::cout << "first = " << first << '\n';
    v.reserve(1000);                                // reallocation: 'first' now dangles
    std::cout << "after reserve, use v[0] again instead of the old reference: " << v[0] << '\n';
}
```

## Practice

1. Read numbers until 0 into a vector and print them in reverse.
2. Remove duplicates from a sorted vector using `std::unique` + `erase`.
3. Measure the time of 10 million `push_back`s with and without `reserve`.
4. Why is keeping a pointer to `v[0]` dangerous while pushing elements?

---

[⬅ Day 033](../Day-033-C-Style-Arrays-and-std-array/README.md) · [🏠 Home](../README.md) · [Day 035 ➡](../Day-035-Multi-Dimensional-Data-Matrices-and-Grids/README.md)
