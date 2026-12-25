# Day 073 · Unordered Containers and Custom Hash Functions

_The Standard Template Library_

`unordered_set`, `unordered_map`, `unordered_multiset`, `unordered_multimap`: **hash tables**, average O(1) operations, no order.
- Buckets: `bucket_count()`, `load_factor()`, `max_load_factor()`, `rehash()`, `reserve()`.
- Keys need `std::hash<K>` and `operator==`. For your own types, specialise `std::hash` or pass a hasher type. Combine member hashes (e.g. `h1 ^ (h2 << 1)` or a better mixer).
- Worst case O(n) when many keys collide; adversarial inputs can exploit weak hashes.
- Prefer `unordered_map` for fast lookups when order doesn't matter; `map` when you need sorted keys or range queries.

## Examples

### Example 1: unordered_map: fast lookups, buckets and reserve  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <string>
#include <unordered_map>

int main() {
    std::unordered_map<std::string, double> tariff{{"domestic", 4.5}, {"commercial", 7.8}, {"industrial", 6.9}, {"agriculture", 1.2}};
    tariff["street-light"] = 5.0;
    for (const auto& [k, v] : tariff) std::cout << k << '=' << v << ' ';
    std::cout << "(no particular order)\n";
    std::cout << "buckets " << tariff.bucket_count() << ", load factor " << tariff.load_factor() << ", 'domestic' is in bucket " << tariff.bucket("domestic") << '\n';
    std::unordered_map<int, int> big;
    big.reserve(100'000);                               // avoids repeated rehashing
    for (int i = 0; i < 100'000; ++i) big[i * 7] = i;
    std::cout << "big map size " << big.size() << ", lookup 700 -> " << big.at(700) << ", contains 701? " << std::boolalpha << big.contains(701) << '\n';
}
```

### Example 2: Hashing your own types: a grid position key  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <cstddef>
#include <functional>
#include <iostream>
#include <unordered_map>
#include <unordered_set>

struct Pos {
    int row, col;
    bool operator==(const Pos&) const = default;
};

template <>
struct std::hash<Pos> {                                       // specialise std::hash
    std::size_t operator()(const Pos& p) const noexcept {
        std::size_t h1 = std::hash<int>{}(p.row), h2 = std::hash<int>{}(p.col);
        return h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2));   // boost-style hash combine
    }
};

struct PairHash {                                             // or pass a hasher as a template argument
    std::size_t operator()(const std::pair<int, int>& p) const noexcept { return std::hash<long long>{}((static_cast<long long>(p.first) << 32) ^ p.second); }
};

int main() {
    std::unordered_set<Pos> mines{{1, 2}, {3, 4}, {5, 5}};
    std::cout << std::boolalpha << "mine at (3,4)? " << mines.contains({3, 4}) << ", at (4,3)? " << mines.contains({4, 3}) << '\n';
    std::unordered_map<std::pair<int, int>, double, PairHash> lineFlow{{{1, 2}, 120.5}, {{2, 3}, 80.2}};
    std::cout << "flow on line 1-2: " << lineFlow.at({1, 2}) << " MW\n";
}
```

### Example 3: map vs unordered_map: a timing comparison and when order matters  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <chrono>
#include <iostream>
#include <map>
#include <random>
#include <unordered_map>

int main() {
    std::mt19937 gen(1);
    std::uniform_int_distribution<int> d(0, 10'000'000);
    std::map<int, int> ordered;
    std::unordered_map<int, int> hashed;
    hashed.reserve(200'000);
    for (int i = 0; i < 200'000; ++i) { int k = d(gen); ordered[k] = i; hashed[k] = i; }
    auto t0 = std::chrono::steady_clock::now();
    long long a = 0, b = 0;
    for (int i = 0; i < 200'000; ++i) a += ordered.count(i * 37);
    auto t1 = std::chrono::steady_clock::now();
    for (int i = 0; i < 200'000; ++i) b += hashed.count(i * 37);
    auto t2 = std::chrono::steady_clock::now();
    std::cout << "same answers: " << std::boolalpha << (a == b) << ", unordered_map lookups faster: " << ((t2 - t1) < (t1 - t0)) << '\n';
    std::cout << "but only std::map can give the smallest key directly: " << ordered.begin()->first << '\n';
}
```

## Practice

1. Find the first repeated element of a vector with an `unordered_set`.
2. Group anagrams with `unordered_map<std::string, std::vector<std::string>>`.
3. Write a hash for a struct `{std::string name; int year;}`.
4. Why is `unordered_map` iteration order unpredictable?

---

[⬅ Day 072](../Day-072-Ordered-Associative-Containers-set-multiset-map-and-multimap/README.md) · [🏠 Home](../README.md) · [Day 074 ➡](../Day-074-Container-Adapters-stack-queue-and-priority-queue/README.md)
