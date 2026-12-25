# Day 041 · Pointer Arithmetic, Arrays and C Strings

_Pointers and Memory_

- `p + 1` moves by `sizeof(*p)` bytes. For an array `a`, `a[i] == *(a + i)`.
- Subtracting two pointers into the same array gives the distance (`std::ptrdiff_t`).
- Valid range: from the first element up to **one past the end** (you may form but not dereference the end pointer).
- **C strings** are `char` arrays ending with `'\0'`; `strlen`, `strcpy`, `strcmp` from `<cstring>`. They are error-prone (buffer overflows) — prefer `std::string`, use C strings only for C APIs.

## Examples

### Example 1: Walking an array with pointers  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>

int main() {
    double v[] = {229.5, 231.0, 230.2, 228.7, 232.1};
    double* begin = v;
    double* end = v + 5;                              // one past the end
    for (double* p = begin; p != end; ++p) std::cout << *p << ' ';
    std::cout << "\nv[2] = " << v[2] << ", *(v + 2) = " << *(v + 2) << ", 2[v] = " << 2[v] << " (curiosity)\n";
    std::cout << "distance end - begin = " << end - begin << ", bytes between = " << (reinterpret_cast<char*>(end) - reinterpret_cast<char*>(begin)) << '\n';
    double* maxPtr = begin;
    for (double* p = begin + 1; p != end; ++p) if (*p > *maxPtr) maxPtr = p;
    std::cout << "max " << *maxPtr << " at index " << maxPtr - begin << '\n';
}
```

### Example 2: C strings by hand and with <cstring>  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <cstring>
#include <iostream>

std::size_t myStrlen(const char* s) {
    const char* p = s;
    while (*p) ++p;
    return static_cast<std::size_t>(p - s);
}

void myReverse(char* s) {
    char* l = s;
    char* r = s + myStrlen(s) - 1;
    while (l < r) { char t = *l; *l++ = *r; *r-- = t; }
}

int main() {
    char name[32] = "transformer";
    std::cout << "length " << myStrlen(name) << " (strlen " << std::strlen(name) << ")\n";
    myReverse(name);
    std::cout << "reversed: " << name << '\n';
    char buffer[16];
    std::strncpy(buffer, "a very long text that does not fit", sizeof buffer - 1);
    buffer[sizeof buffer - 1] = '\0';                     // strncpy may not terminate: do it yourself
    std::cout << "truncated safely: " << buffer << '\n';
    std::cout << "strcmp(\"abc\", \"abd\") = " << std::strcmp("abc", "abd") << " (negative: less)\n";
}
```

### Example 3: Pointers as iterators: the same algorithm works for arrays and vectors  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <vector>

template <typename It>
It findFirstAbove(It first, It last, double limit) {      // works with pointers AND iterators
    for (; first != last; ++first) if (*first > limit) return first;
    return last;
}

int main() {
    double arr[] = {12.5, 48.0, 63.2, 22.1};
    std::vector<double> vec{5.0, 7.5, 91.3, 12.0};
    double* p = findFirstAbove(arr, arr + 4, 50);
    auto it = findFirstAbove(vec.begin(), vec.end(), 50);
    std::cout << "array: " << *p << " at " << p - arr << ", vector: " << *it << " at " << it - vec.begin() << '\n';
    std::sort(arr, arr + 4);                                // standard algorithms take pointers too
    std::cout << "sorted array: " << arr[0] << ' ' << arr[1] << ' ' << arr[2] << ' ' << arr[3] << '\n';
}
```

## Practice

1. Sum an array using only pointers (no `[]`).
2. Write `myStrcpy(char* dst, const char* src)`.
3. Count words in a C string using pointer arithmetic.
4. Why is dereferencing the "one past the end" pointer undefined behaviour?

---

[⬅ Day 040](../Day-040-Pointers-Addresses-Dereferencing-and-nullptr/README.md) · [🏠 Home](../README.md) · [Day 042 ➡](../Day-042-References-vs-Pointers-and-Function-Pointers/README.md)
