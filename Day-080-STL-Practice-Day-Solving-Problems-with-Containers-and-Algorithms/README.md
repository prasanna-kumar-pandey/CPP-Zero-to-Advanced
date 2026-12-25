# Day 080 · STL Practice Day: Solving Problems with Containers and Algorithms

_The Standard Template Library_

## Classic STL problems
- **Two-sum** with `unordered_map`
- **Group anagrams** with `map<string, vector<string>>`
- **Top-K frequent words** with `unordered_map` + `partial_sort`
- **Interval merging** with `sort` + one pass
- **LRU cache** with `list` + `unordered_map` of iterators (O(1) get/put)
- **Graph BFS** for shortest hops with `queue` + `unordered_map`

## Examples

### Example 1: Two-sum, group anagrams and top-K frequent words  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
    std::vector<int> prices{120, 450, 300, 75, 980, 525};
    std::unordered_map<int, std::size_t> seen;
    for (std::size_t i = 0; i < prices.size(); ++i) {
        if (auto it = seen.find(600 - prices[i]); it != seen.end()) { std::cout << "two items costing 600: indexes " << it->second << " and " << i << '\n'; break; }
        seen[prices[i]] = i;
    }
    std::map<std::string, std::vector<std::string>> groups;
    for (std::string w : {"listen", "silent", "enlist", "google", "gogole", "cat", "act", "dog"}) {
        std::string key = w;
        std::sort(key.begin(), key.end());
        groups[key].push_back(w);
    }
    for (const auto& [k, g] : groups) { for (const auto& w : g) std::cout << w << ' '; std::cout << "| "; }
    std::cout << '\n';
    std::istringstream text("java c++ python c++ java c++ rust go python c++ java");
    std::unordered_map<std::string, int> freq;
    for (std::string w; text >> w;) ++freq[w];
    std::vector<std::pair<std::string, int>> items(freq.begin(), freq.end());
    std::partial_sort(items.begin(), items.begin() + 3, items.end(), [](const auto& a, const auto& b) { return a.second != b.second ? a.second > b.second : a.first < b.first; });
    for (int i = 0; i < 3; ++i) std::cout << items[static_cast<std::size_t>(i)].first << '=' << items[static_cast<std::size_t>(i)].second << ' ';
    std::cout << '\n';
}
```

### Example 2: An O(1) LRU cache with list and unordered_map  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <list>
#include <optional>
#include <string>
#include <unordered_map>

class LruCache {
public:
    explicit LruCache(std::size_t cap) : cap_(cap) {}
    std::optional<std::string> get(const std::string& key) {
        auto it = index_.find(key);
        if (it == index_.end()) return std::nullopt;
        items_.splice(items_.begin(), items_, it->second);          // move to the front in O(1)
        return it->second->second;
    }
    void put(const std::string& key, std::string value) {
        if (auto it = index_.find(key); it != index_.end()) {
            it->second->second = std::move(value);
            items_.splice(items_.begin(), items_, it->second);
            return;
        }
        if (items_.size() == cap_) { index_.erase(items_.back().first); items_.pop_back(); }   // evict the least recently used
        items_.emplace_front(key, std::move(value));
        index_[key] = items_.begin();
    }
    void print() const { for (const auto& [k, v] : items_) std::cout << k << ' '; std::cout << "(most recent first)\n"; }
private:
    std::size_t cap_;
    std::list<std::pair<std::string, std::string>> items_;
    std::unordered_map<std::string, std::list<std::pair<std::string, std::string>>::iterator> index_;
};

int main() {
    LruCache c(3);
    c.put("/home", "<home>"); c.put("/courses", "<courses>"); c.put("/cpp", "<c++ notes>");
    c.get("/home");
    c.put("/python", "<python>");                                   // evicts /courses
    c.print();
    std::cout << "/courses cached? " << (c.get("/courses") ? "yes" : "no") << ", /cpp -> " << *c.get("/cpp") << '\n';
}
```

### Example 3: Merging intervals and BFS shortest hops between substations  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
    std::vector<std::pair<int, int>> outages{{9, 11}, {1, 3}, {2, 6}, {8, 10}, {15, 18}, {17, 20}};
    std::sort(outages.begin(), outages.end());
    std::vector<std::pair<int, int>> merged;
    for (auto [s, e] : outages) {
        if (merged.empty() || merged.back().second < s) merged.push_back({s, e});
        else merged.back().second = std::max(merged.back().second, e);
    }
    std::cout << "merged outage windows:";
    for (auto [s, e] : merged) std::cout << " [" << s << ',' << e << ']';
    std::cout << '\n';

    std::unordered_map<std::string, std::vector<std::string>> g;
    auto link = [&](const std::string& a, const std::string& b) { g[a].push_back(b); g[b].push_back(a); };
    link("Panipat", "Karnal"); link("Karnal", "Kurukshetra"); link("Kurukshetra", "Ambala"); link("Panipat", "Jind");
    link("Jind", "Kaithal"); link("Kaithal", "Kurukshetra"); link("Ambala", "Yamunanagar");
    std::unordered_map<std::string, std::string> parent{{"Jind", ""}};
    std::queue<std::string> q;
    q.push("Jind");
    while (!q.empty()) {
        auto cur = q.front(); q.pop();
        for (const auto& n : g[cur]) if (!parent.contains(n)) { parent[n] = cur; q.push(n); }
    }
    std::vector<std::string> path;
    for (std::string at = "Yamunanagar"; !at.empty(); at = parent[at]) path.push_back(at);
    std::reverse(path.begin(), path.end());
    std::cout << "fewest hops Jind -> Yamunanagar:";
    for (const auto& p : path) std::cout << ' ' << p;
    std::cout << '\n';
}
```

## Practice

1. Find the longest consecutive sequence in an unsorted vector with an `unordered_set`.
2. Implement the sliding-window maximum with a `deque`.
3. Count distinct elements in every window of size k.
4. Detect a cycle in a directed graph stored as `unordered_map<int, vector<int>>`.

---

[⬅ Day 079](../Day-079-Ranges-and-Views-C-20/README.md) · [🏠 Home](../README.md) · [Day 081 ➡](../Day-081-Exceptions-throw-try-catch-and-Stack-Unwinding/README.md)
