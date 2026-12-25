# Day 071 · Sequence Containers: vector, deque, list, forward_list and array

_The Standard Template Library_

| Container | Structure | Fast | Slow | Notes |
|-----------|-----------|------|------|-------|
| `vector` | dynamic array | random access, push/pop back | insert/erase in front/middle | default choice |
| `deque` | blocks of arrays | push/pop **both ends**, random access | middle insert | no invalidation of elements on push_front/back |
| `list` | doubly linked list | insert/erase anywhere (with iterator), `splice` | random access, cache misses | iterators stay valid |
| `forward_list` | singly linked list | insert_after | everything else | smallest overhead |
| `array` | fixed array | everything | can't grow | lives on the stack |
`list` has its own `sort`, `merge`, `remove_if`, `unique`, `reverse`, `splice`.

## Examples

### Example 1: deque: a double-ended sliding window  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <deque>
#include <iostream>

int main() {
    std::deque<int> window;
    const std::size_t size = 4;
    for (int v : {230, 232, 229, 241, 250, 238, 231}) {
        window.push_back(v);
        if (window.size() > size) window.pop_front();     // O(1) at the front too
        double avg = 0;
        for (int x : window) avg += x;
        std::cout << "new " << v << " -> window";
        for (int x : window) std::cout << ' ' << x;
        std::cout << ", average " << avg / static_cast<double>(window.size()) << '\n';
    }
    window.push_front(0);
    std::cout << "push_front works too: front " << window.front() << ", window[2] = " << window[2] << '\n';
}
```

### Example 2: list: stable iterators, splice and list-specific operations  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <list>
#include <string>

void print(const std::string& label, const std::list<std::string>& l) {
    std::cout << label << ':';
    for (const auto& s : l) std::cout << ' ' << s;
    std::cout << '\n';
}

int main() {
    std::list<std::string> queue{"Gita", "Harsh", "Ira", "Jai"};
    auto ira = std::next(queue.begin(), 2);
    queue.push_front("VIP-Kunal");
    queue.insert(ira, "Hema");                 // insert before Ira: 'ira' iterator is still valid
    print("queue", queue);
    std::list<std::string> priority{"Ambulance", "Fire"};
    queue.splice(queue.begin(), priority);     // move nodes from one list to another: O(1), no copying
    print("after splice", queue);
    print("priority now", priority);
    queue.remove_if([](const std::string& s) { return s.starts_with("VIP"); });
    queue.sort();
    print("sorted, VIPs removed", queue);
    std::cout << "*ira still points to " << *ira << '\n';
}
```

### Example 3: Choosing a container: benchmark of front insertion and random access  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <chrono>
#include <deque>
#include <iostream>
#include <list>
#include <vector>

template <typename F>
long long timeUs(F f) {
    auto t0 = std::chrono::steady_clock::now();
    f();
    return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - t0).count();
}

int main() {
    const int n = 20'000;
    std::vector<int> v;
    std::deque<int> d;
    std::list<int> l;
    auto tv = timeUs([&] { for (int i = 0; i < n; ++i) v.insert(v.begin(), i); });
    auto td = timeUs([&] { for (int i = 0; i < n; ++i) d.push_front(i); });
    auto tl = timeUs([&] { for (int i = 0; i < n; ++i) l.push_front(i); });
    std::cout << "front insertion: deque and list beat vector: " << std::boolalpha << (td < tv && tl < tv) << '\n';
    long long s1 = 0, s2 = 0;
    auto rv = timeUs([&] { for (int i = 0; i < n; ++i) s1 += v[static_cast<std::size_t>(i * 7 % n)]; });
    auto rl = timeUs([&] { for (int i = 0; i < 2000; ++i) { auto it = l.begin(); std::advance(it, i * 7 % n); s2 += *it; } });
    std::cout << "random access: vector (" << n << " lookups) faster than list (only 2000 lookups): " << (rv < rl) << '\n';
    std::cout << "sizes " << v.size() << ' ' << d.size() << ' ' << l.size() << " (sums " << (s1 > 0) << (s2 > 0) << ")\n";
}
```

## Practice

1. Implement a browser history with back/forward using two deques.
2. Use `std::list::splice` to move all odd numbers to the end of a list.
3. When would you choose `forward_list` over `list`?
4. Measure `push_back` on vector vs deque for 10 million ints.

---

[⬅ Day 070](../Day-070-STL-Overview-and-Iterators/README.md) · [🏠 Home](../README.md) · [Day 072 ➡](../Day-072-Ordered-Associative-Containers-set-multiset-map-and-multimap/README.md)
