# Day 072 · Ordered Associative Containers: set, multiset, map and multimap

_The Standard Template Library_

Balanced binary search trees (usually red-black): **sorted**, O(log n) insert/find/erase, bidirectional iterators.
| Container | Holds | Duplicates |
|-----------|-------|-----------|
| `set<K>` | keys | no |
| `multiset<K>` | keys | yes |
| `map<K, V>` | key → value | unique keys |
| `multimap<K, V>` | key → value | repeated keys |
Key operations: `insert`, `emplace`, `try_emplace`, `insert_or_assign`, `find`, `contains` (C++20), `count`, `erase`, `lower_bound`, `upper_bound`, `equal_range`, `extract` (C++17, move nodes).
- `map[key]` **inserts** a default value if the key is missing; use `find` or `at` to read without inserting.
- Custom order: `std::set<T, Compare>` with a comparator; `std::greater<>` for descending.

## Examples

### Example 1: map: word counts, safe lookups and ordered iteration  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <map>
#include <sstream>
#include <string>

int main() {
    std::string text = "the grid supplies power and the micro grid supplies power when the main grid fails";
    std::map<std::string, int> freq;
    std::istringstream in(text);
    for (std::string w; in >> w;) ++freq[w];                      // operator[] creates missing keys with 0
    for (const auto& [word, n] : freq) std::cout << word << '=' << n << ' ';
    std::cout << '\n';
    if (auto it = freq.find("solar"); it == freq.end()) std::cout << "solar not found (find does not insert)\n";
    std::cout << std::boolalpha << "contains grid: " << freq.contains("grid") << ", at(\"the\") = " << freq.at("the") << '\n';
    auto [it, inserted] = freq.try_emplace("battery", 1);
    std::cout << "try_emplace battery: inserted " << inserted << ", value " << it->second << '\n';
    freq.insert_or_assign("power", 99);
    std::cout << "power now " << freq["power"] << ", size " << freq.size() << '\n';
}
```

### Example 2: set and multiset with lower_bound: picking standard ratings  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <functional>
#include <iostream>
#include <set>

int main() {
    std::set<int> mcb{6, 10, 16, 20, 25, 32, 40, 50, 63};
    for (int load : {7, 18, 32, 45, 70}) {
        auto it = mcb.lower_bound(load);                   // smallest rating >= load
        std::cout << "load " << load << " A -> MCB " << (it == mcb.end() ? std::string("none, use an MCCB") : std::to_string(*it) + " A") << '\n';
    }
    std::multiset<double, std::greater<>> scores{8.9, 9.2, 9.4, 8.9, 7.8, 9.2};   // descending, duplicates allowed
    std::cout << "scores:";
    for (double s : scores) std::cout << ' ' << s;
    std::cout << "\ncount of 8.9: " << scores.count(8.9) << '\n';
    auto [lo, hi] = mcb.equal_range(25);
    std::cout << "equal_range(25) contains " << std::distance(lo, hi) << " element\n";
}
```

### Example 3: multimap, custom comparators and range queries on a time series  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <algorithm>
#include <cctype>
#include <iostream>
#include <map>
#include <string>

struct CaseInsensitive {
    bool operator()(const std::string& a, const std::string& b) const {
        return std::lexicographical_compare(a.begin(), a.end(), b.begin(), b.end(), [](char x, char y) { return std::tolower(static_cast<unsigned char>(x)) < std::tolower(static_cast<unsigned char>(y)); });
    }
};

int main() {
    std::multimap<std::string, std::string> phoneBook{{"Asha", "98xxxx0001"}, {"Bilal", "97xxxx0002"}, {"Asha", "99xxxx0003"}};
    auto [b, e] = phoneBook.equal_range("Asha");
    std::cout << "Asha's numbers:";
    for (auto it = b; it != e; ++it) std::cout << ' ' << it->second;
    std::cout << '\n';

    std::map<std::string, int, CaseInsensitive> stock{{"MCB", 40}, {"fuse", 15}};
    std::cout << "lookup 'mcb' with a case-insensitive map: " << stock.at("mcb") << '\n';

    std::map<std::string, double> load{{"08:00", 42}, {"10:00", 55.5}, {"12:00", 61.2}, {"14:00", 58}, {"18:00", 71.4}, {"22:00", 39.9}};
    std::cout << "between 10:00 and 14:00:";
    for (auto it = load.lower_bound("10:00"); it != load.upper_bound("14:00"); ++it) std::cout << ' ' << it->first << '=' << it->second;
    std::cout << "\nfirst " << load.begin()->first << ", last " << load.rbegin()->first << '\n';
}
```

## Practice

1. Count the frequency of each character in a string with `std::map<char, int>`.
2. Store students in a `std::set` sorted by CGPA descending then name.
3. Use `std::multimap` to group cities by state.
4. Explain why `map["x"]` on a const map does not compile.

---

[⬅ Day 071](../Day-071-Sequence-Containers-vector-deque-list-forward-list-and-array/README.md) · [🏠 Home](../README.md) · [Day 073 ➡](../Day-073-Unordered-Containers-and-Custom-Hash-Functions/README.md)
