# Day 113 · Graph Algorithms: BFS, DFS, Topological Sort, Dijkstra and Union-Find

_Data Structures and Algorithms in C++_

## Representation
- Adjacency list `std::vector<std::vector<int>>` (or with weights `vector<vector<pair<int, double>>>`) — O(V + E) memory, the usual choice.
- Adjacency matrix — O(V²), fast edge checks for dense graphs.
## Algorithms
| Problem | Algorithm | Complexity |
|---------|-----------|------------|
| shortest path, unweighted | BFS | O(V + E) |
| connectivity, cycles, components | DFS | O(V + E) |
| task order with dependencies | topological sort (Kahn / DFS) | O(V + E) |
| shortest path, non-negative weights | Dijkstra with a min-heap | O((V + E) log V) |
| negative weights | Bellman–Ford | O(V·E) |
| all pairs | Floyd–Warshall | O(V³) |
| minimum spanning tree | Kruskal (+ union-find) / Prim | O(E log E) |

## Examples

### Example 1: BFS, DFS, connected components and cycle detection  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <functional>
#include <iostream>
#include <queue>
#include <vector>

int main() {
    int n = 9;
    std::vector<std::vector<int>> g(static_cast<std::size_t>(n));
    auto edge = [&](int a, int b) { g[static_cast<std::size_t>(a)].push_back(b); g[static_cast<std::size_t>(b)].push_back(a); };
    edge(0, 1); edge(0, 2); edge(1, 3); edge(2, 3); edge(3, 4); edge(5, 6); edge(7, 8);
    std::vector<int> dist(static_cast<std::size_t>(n), -1);
    std::queue<int> q;
    dist[0] = 0;
    q.push(0);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g[static_cast<std::size_t>(u)]) if (dist[static_cast<std::size_t>(v)] < 0) { dist[static_cast<std::size_t>(v)] = dist[static_cast<std::size_t>(u)] + 1; q.push(v); }
    }
    std::cout << "BFS hops from 0:";
    for (int i = 0; i < n; ++i) std::cout << ' ' << i << '=' << dist[static_cast<std::size_t>(i)];
    std::vector<int> comp(static_cast<std::size_t>(n), -1);
    bool cycle = false;
    std::function<void(int, int, int)> dfs = [&](int u, int parent, int c) {
        comp[static_cast<std::size_t>(u)] = c;
        for (int v : g[static_cast<std::size_t>(u)]) {
            if (comp[static_cast<std::size_t>(v)] < 0) dfs(v, u, c);
            else if (v != parent) cycle = true;          // visited and not our parent: a cycle
        }
    };
    int components = 0;
    for (int i = 0; i < n; ++i) if (comp[static_cast<std::size_t>(i)] < 0) dfs(i, -1, components++);
    std::cout << "\ncomponents: " << components << ", component of node 6: " << comp[6] << ", graph has a cycle: " << std::boolalpha << cycle << '\n';
}
```

### Example 2: Topological sort: the order of commissioning tasks  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> tasks{"civil works", "earthing", "mount panels", "lay cables", "install inverter", "wire DB", "testing", "grid sync"};
    std::vector<std::pair<int, int>> before{{0, 1}, {0, 2}, {2, 3}, {1, 5}, {3, 4}, {4, 5}, {5, 6}, {6, 7}};   // first must happen before second
    std::size_t n = tasks.size();
    std::vector<std::vector<int>> g(n);
    std::vector<int> indeg(n);
    for (auto [a, b] : before) { g[static_cast<std::size_t>(a)].push_back(b); ++indeg[static_cast<std::size_t>(b)]; }
    std::queue<int> ready;                                         // Kahn's algorithm
    for (std::size_t i = 0; i < n; ++i) if (indeg[i] == 0) ready.push(static_cast<int>(i));
    std::vector<int> order;
    while (!ready.empty()) {
        int u = ready.front(); ready.pop();
        order.push_back(u);
        for (int v : g[static_cast<std::size_t>(u)]) if (--indeg[static_cast<std::size_t>(v)] == 0) ready.push(v);
    }
    if (order.size() != n) { std::cout << "cycle in dependencies!\n"; return 1; }
    for (std::size_t i = 0; i < order.size(); ++i) std::cout << i + 1 << ". " << tasks[static_cast<std::size_t>(order[i])] << '\n';
}
```

### Example 3: Dijkstra with a priority queue and path reconstruction  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> bus{"Gen", "S1", "S2", "S3", "S4", "Load"};
    std::vector<std::vector<std::pair<int, double>>> g(bus.size());
    auto line = [&](int a, int b, double ohms) { g[static_cast<std::size_t>(a)].push_back({b, ohms}); g[static_cast<std::size_t>(b)].push_back({a, ohms}); };
    line(0, 1, 0.4); line(0, 2, 1.1); line(1, 2, 0.5); line(1, 3, 1.4); line(2, 3, 0.3); line(2, 4, 1.2); line(3, 5, 0.6); line(4, 5, 0.2);
    const double INF = std::numeric_limits<double>::infinity();
    std::vector<double> dist(bus.size(), INF);
    std::vector<int> prev(bus.size(), -1);
    using Item = std::pair<double, int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<>> pq;
    dist[0] = 0;
    pq.push({0, 0});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[static_cast<std::size_t>(u)]) continue;           // stale entry
        for (auto [v, w] : g[static_cast<std::size_t>(u)])
            if (d + w < dist[static_cast<std::size_t>(v)]) { dist[static_cast<std::size_t>(v)] = d + w; prev[static_cast<std::size_t>(v)] = u; pq.push({dist[static_cast<std::size_t>(v)], v}); }
    }
    for (std::size_t t = 1; t < bus.size(); ++t) {
        std::vector<std::string> path;
        for (int at = static_cast<int>(t); at != -1; at = prev[static_cast<std::size_t>(at)]) path.push_back(bus[static_cast<std::size_t>(at)]);
        std::reverse(path.begin(), path.end());
        std::cout << bus[t] << ": " << dist[t] << " ohm via";
        for (const auto& p : path) std::cout << ' ' << p;
        std::cout << '\n';
    }
}
```

### Example 4: Union-find and Kruskal's minimum spanning tree for laying cables  ([`example_4.cpp`](example_4.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <tuple>
#include <vector>

class DisjointSet {
public:
    explicit DisjointSet(std::size_t n) : parent_(n), rank_(n) { std::iota(parent_.begin(), parent_.end(), 0); }
    std::size_t find(std::size_t x) { return parent_[x] == x ? x : parent_[x] = find(parent_[x]); }   // path compression
    bool unite(std::size_t a, std::size_t b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (rank_[a] < rank_[b]) std::swap(a, b);
        parent_[b] = a;
        if (rank_[a] == rank_[b]) ++rank_[a];
        return true;
    }
private:
    std::vector<std::size_t> parent_, rank_;
};

int main() {
    std::vector<std::string> blocks{"Admin", "Library", "Hostel", "Lab", "Canteen", "Sports"};
    std::vector<std::tuple<int, std::size_t, std::size_t>> cables{{120, 0, 1}, {300, 0, 2}, {90, 1, 3}, {150, 1, 2}, {200, 2, 4}, {80, 3, 4}, {260, 4, 5}, {170, 2, 5}, {310, 0, 5}};
    std::sort(cables.begin(), cables.end());
    DisjointSet ds(blocks.size());
    int total = 0;
    for (auto [metres, a, b] : cables)
        if (ds.unite(a, b)) { total += metres; std::cout << blocks[a] << " - " << blocks[b] << ": " << metres << " m\n"; }
    std::cout << "minimum cable length " << total << " m\n";
}
```

## Practice

1. Count islands in a grid of 0s and 1s with BFS.
2. Detect a cycle in a directed graph with DFS colours.
3. Implement Bellman–Ford and test it with a negative edge.
4. Implement Prim's algorithm and compare its result with Kruskal's.

---

[⬅ Day 112](../Day-112-Sorting-Algorithms-Implemented-as-Templates/README.md) · [🏠 Home](../README.md) · [Day 114 ➡](../Day-114-Dynamic-Programming/README.md)
